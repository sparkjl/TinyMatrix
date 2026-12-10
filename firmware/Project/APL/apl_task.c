#include "includes.h"

#ifdef osCMSIS_KERNEL
osThreadId pTaskHandle_MainHandle;
osThreadId pTaskHandle_DisplayHandle;
osThreadId pTaskHandle_SysDataHandle;
osThreadId pTaskHandle_DiscreteIO;
osThreadId pTaskHandle_ComMessage;
osTimerId  pTimerHandle_KeyScan;
osTimerId  pTimerHandle_SysTimer;
osTimerId  pTimerHandle_MenuHandle;
osSemaphoreId pSemaphoreHandle_DisplayRefresh;      /* binary semaphore: released by TIM2 ISR to wake the led matrix display task */

void TaskMainHandle(void const * argument)
{
  for(;;)
  {
    if(!STM_MatrixBlink && hub75_blink)
    {
      if(hub75_color++ == HUB75_Color_White)
        hub75_color = HUB75_Color_Red;
      STM_MatrixBlink = 1;      /* executed every 1000ms */
    }

    if(!STM_FontHandle)
    {
      if(font_mode == 0)
      {
        apl_ulink_handle();
      }
      else if(font_mode == 1)
      {
        apl_ulink_handle();
      }
      else if(font_mode == 2)
      {
      }
      STM_FontHandle = 2;       /* executed every 10ms */
    }

    osDelay(1);
  }
}

void TaskDisplayHandle(void const * argument)
{
  for(;;)
  {
    osSemaphoreWait(pSemaphoreHandle_DisplayRefresh, osWaitForever);
    api_tim_handle();

    apl_menu_frame_boundary();

    if(!STM_MatrixShift && led_matrix_shift_enable)
    {
      if(sys_data.font_size == 12)
      {
        apl_font_rolling( 0, sys_data.font_text[0], 12, &roll[0]);
        apl_font_rolling(13, sys_data.font_text[1], 12, &roll[1]);
        apl_font_rolling(26, sys_data.font_text[2], 12, &roll[2]);
        apl_font_rolling(39, sys_data.font_text[3], 12, &roll[3]);
        apl_font_rolling(52, sys_data.font_text[4], 12, &roll[4]);
      }
      else if(sys_data.font_size == 16)
      {
        apl_font_rolling( 0, sys_data.font_text[0], 16, &roll[0]);
        apl_font_rolling(16, sys_data.font_text[1], 16, &roll[1]);
        apl_font_rolling(32, sys_data.font_text[2], 16, &roll[2]);
        apl_font_rolling(48, sys_data.font_text[3], 16, &roll[3]);
      }
      else if(sys_data.font_size == 24)
      {
        apl_font_rolling( 5, sys_data.font_text[0], 24, &roll[0]);
        apl_font_rolling(35, sys_data.font_text[1], 24, &roll[1]);
      }
      else
      {
        apl_font_rolling( 0, sys_data.font_text[0], 16, &roll[0]);
        apl_font_rolling(16, sys_data.font_text[1], 16, &roll[1]);
        apl_font_rolling(32, sys_data.font_text[2], 16, &roll[2]);
        apl_font_rolling(48, sys_data.font_text[3], 16, &roll[3]);
      }
      STM_MatrixShift = sys_data.shift_period/5;
    }
  }
}

void TaskSysDataHandle(void const * argument)
{
  for(;;)
  {
    if(apl_sys_data_changed())
    {
      apl_sys_data_write();
    }

    osDelay(2000);
  }
}

void TaskDiscreteIO(void const * argument)
{
  for(;;)
  {
    LED1_TOGGLE();

    apl_clock_tick();
    apl_menu_periodic_1hz();

    osDelay(1000);
  }
}

void TimerCallback(void const *argument)
{
    /* The type of callback parameter is TimerHandle_t, get timer ID via pvTimerGetTimerID() */
    uint32_t timer_id = (uint32_t)(uintptr_t)pvTimerGetTimerID((TimerHandle_t)argument);
    
    switch (timer_id) 
    {
        case 1:     /* executed every 50ms */
            bsp_key_scan();
            break;
        case 2:     /* executed every 5ms */
            api_tim_tick();
            break;
        case 3:     /* executed every 100ms */
            apl_menu_handle();
            break;

        default:
            break;
    }
}

void StartPreTask(void)
{
    osTimerDef(TimerKeyScan, TimerCallback);
    pTimerHandle_KeyScan = osTimerCreate(osTimer(TimerKeyScan), osTimerPeriodic, (void*)1);
    osTimerStart(pTimerHandle_KeyScan, 50);
    
    osTimerDef(TimerSystem, TimerCallback);
    pTimerHandle_SysTimer = osTimerCreate(osTimer(TimerSystem), osTimerPeriodic, (void*)2);
    osTimerStart(pTimerHandle_SysTimer, 5);
    
    osTimerDef(TimerMenuHandle, TimerCallback);
    pTimerHandle_MenuHandle = osTimerCreate(osTimer(TimerMenuHandle), osTimerPeriodic, (void*)3);
    osTimerStart(pTimerHandle_MenuHandle, 100);

    osSemaphoreDef(DisplayRefresh);
    pSemaphoreHandle_DisplayRefresh = osSemaphoreCreate(osSemaphore(DisplayRefresh), 1);
    if (pSemaphoreHandle_DisplayRefresh != NULL)
    {
      osSemaphoreWait(pSemaphoreHandle_DisplayRefresh, 0);
    }

    osThreadDef(TaskMainHandle, TaskMainHandle, osPriorityNormal, 0, 128);
    pTaskHandle_MainHandle = osThreadCreate(osThread(TaskMainHandle), NULL);
    osThreadDef(TaskDisplayHandle, TaskDisplayHandle, osPriorityNormal, 0, 128);
    pTaskHandle_DisplayHandle = osThreadCreate(osThread(TaskDisplayHandle), NULL);
    osThreadDef(TaskSysDataHandle, TaskSysDataHandle, osPriorityNormal, 0, 128);
    pTaskHandle_SysDataHandle = osThreadCreate(osThread(TaskSysDataHandle), NULL);
    osThreadDef(TaskDiscreteIO, TaskDiscreteIO, osPriorityNormal, 0, 128);
    pTaskHandle_DiscreteIO = osThreadCreate(osThread(TaskDiscreteIO), NULL);

    osThreadTerminate(defaultTaskHandle);
}

#else /* osCMSIS_KERNEL */
void Task_Handle(void)
{
  api_task_handle();
}

void Task_Start(void)
{
  /* add your task here */
  api_task_create(Task_SysdataHandle, 2000);
  api_task_create(Task_KeyScan, 30);
  api_task_create(Task_MatrixBlink, 1000);
  api_task_create(Task_MatrixShift, sys_data.shift_period);
  api_task_create(Task_LED1, 1000);
  api_task_create(Task_MenuHandle, 100);
  api_task_create(Task_FontHandle, 10);
  //api_task_create(Task_UartTx, 50);
}

void Task_SysdataHandle(void)
{
  if(apl_sys_data_changed())
  {
    apl_sys_data_write();
  }
}

void Task_MatrixDisplay(void)
{
  if(tim2_is_up == 1)
  {
    api_tim_handle();
    tim2_is_up = 0;
  }
}

void Task_MatrixBlink(void)
{
  static uint8_t r = 255, g = 255, b = 255;

#if 1
  if(hub75_blink)
  {
    if(hub75_color++ == HUB75_Color_White)
      hub75_color = HUB75_Color_Red;
  }
#else
  bsp_hub75_write_panel(r,g,b,10,10);
  r -= 10;
  g -= 10;
  b -= 10;
#endif

}

void Task_MatrixShift(void)
{
  if(sys_data.font_size == 12)
  {
    apl_font_rolling( 0, sys_data.font_text[0], 12, &roll[0]);
    apl_font_rolling(13, sys_data.font_text[1], 12, &roll[1]);
    apl_font_rolling(26, sys_data.font_text[2], 12, &roll[2]);
    apl_font_rolling(39, sys_data.font_text[3], 12, &roll[3]);
    apl_font_rolling(52, sys_data.font_text[4], 12, &roll[4]);
  }
  else if(sys_data.font_size == 16)
  {
    apl_font_rolling( 0, sys_data.font_text[0], 16, &roll[0]);
    apl_font_rolling(16, sys_data.font_text[1], 16, &roll[1]);
    apl_font_rolling(32, sys_data.font_text[2], 16, &roll[2]);
    apl_font_rolling(48, sys_data.font_text[3], 16, &roll[3]);
  }
  else if(sys_data.font_size == 24)
  {
    apl_font_rolling( 5, sys_data.font_text[0], 24, &roll[0]);
    apl_font_rolling(35, sys_data.font_text[1], 24, &roll[1]);
  }
  else
  {
    apl_font_rolling( 0, sys_data.font_text[0], 16, &roll[0]);
    apl_font_rolling(16, sys_data.font_text[1], 16, &roll[1]);
    apl_font_rolling(32, sys_data.font_text[2], 16, &roll[2]);
    apl_font_rolling(48, sys_data.font_text[3], 16, &roll[3]);
  }

}

void Task_MatrixTest(void)
{
  static char i = 0;

  if(i == 0)
  {
    HUB75_OE_L();
    HUB75_CLK_L();
    HUB75_LAT_L();
    HUB75_DR1_L();
    HUB75_DG1_L();
    HUB75_DB1_L();
    HUB75_DR2_L();
    HUB75_DG2_L();
    HUB75_DB2_L();
    HUB75_A_L();
    HUB75_B_L();
    HUB75_C_L();
    HUB75_D_L();
    HUB75_E_L();
  }
  else
  {
    HUB75_OE_H();
    HUB75_CLK_H();
    HUB75_LAT_H();
    HUB75_DR1_H();
    HUB75_DG1_H();
    HUB75_DB1_H();
    HUB75_DR2_H();
    HUB75_DG2_H();
    HUB75_DB2_H();
    HUB75_A_H();
    HUB75_B_H();
    HUB75_C_H();
    HUB75_D_H();
    HUB75_E_H();
  }

  if(++i == 2)
    i = 0;
}

void Task_LED1(void)
{
  LED1_TOGGLE();
}

void Task_KeyScan(void)
{
  bsp_key_scan();
}

void Task_MenuHandle(void)
{
  apl_menu_handle();
}

void Task_FontHandle(void)
{
  if(font_mode == 0)
  {
    apl_ulink_handle();
  }
  else if(font_mode == 1)
  {
    apl_ulink_handle();
  }
  else if(font_mode == 2)
  {
  }
}

void Task_UartTx(void)
{
  //api_uart_tx_start(&uart1, "---* KUKO Labs *---\r\n", 22);
  if(uart1.rx_state != UART_OVER)
    return;
  
  api_uart_tx_start(&uart1, uart1.rx_buff, uart1.rx_count);
  api_uart_rx_start(&uart1);
}
#endif /* osCMSIS_KERNEL */

