#include "includes.h"

uint8_t timer_005ms [TOTAL_005MS_TIMERS];
uint8_t timer_100ms [TOTAL_100MS_TIMERS];
uint8_t timer_01sec [TOTAL_01SEC_TIMERS];
uint8_t timer_01min [TOTAL_01MIN_TIMERS];

volatile uint8_t tim2_is_up = 0;

void DecreaseTimer(uint8_t *timer, uint8_t count)
{
    while (count)
    {
        //__disable_fiq();
        if (*timer)
            (*timer)--;
        //__enable_fiq();
        timer++;
        count--;
    }
}

void api_tim_tick(void)
{
    DecreaseTimer(&timer_005ms[0], TOTAL_005MS_TIMERS);
    if (!clock_005ms)
    {
        clock_005ms = 20;
        DecreaseTimer(&timer_100ms[0], TOTAL_100MS_TIMERS);
        if (!clock_100ms)
        {
            clock_100ms = 10;
            DecreaseTimer(&timer_01sec[0], TOTAL_01SEC_TIMERS);
            if (!clock_01sec)
            {
                clock_01sec = 60;
                DecreaseTimer(&timer_01min[0], TOTAL_01MIN_TIMERS);
            }
        }
    }
}

void api_tim_start(void)
{
  HAL_TIM_Base_Start_IT(&htim2);
}

void api_tim_stop(void)
{
  HAL_TIM_Base_Stop_IT(&htim2);
}

void api_tim_handle(void)
{
  static uint8_t tim_count = 15;

  /*
    HUB75_PANEL_HEIGHT = 64pix
    Freq(LED_Matrix)   = 60Hz
    Freq(TIM_Period)   = Freq(LED_Matrix) * HUB75_PANEL_HEIGHT / 2 * 15 = 60 * 64 / 2 * 15 = 28800Hz
    Period(LED_Matrix_PLANE_0) = TIM_Period * 8;
    Period(LED_Matrix_PLANE_1) = TIM_Period * 4;
    Period(LED_Matrix_PLANE_2) = TIM_Period * 2;
    Period(LED_Matrix_PLANE_3) = TIM_Period * 1;
  */

#if HUB75_COLOR_PANEL_ENABLE
  //if( (tim_count == 15) || (tim_count == 7) || (tim_count == 3) || (tim_count == 1) )
  //{
    bsp_hub75_write_pixel(hub75_panel_buff);
  //}
#else
  if(tim_count == 1)
  {
    bsp_hub75_write_byte(hub75_buff, hub75_color);
  }
#endif
  
  if(tim_count-- == 1)
  {
    //tim_count = 15;
    tim_count = 15 / (sys_data.display_freq / 60);
  }

}

//void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
//{
//  if(htim->Instance == TIM2)
//  {
//    //api_tim_handle();
//    tim2_is_up = 1;
//  }
//
//}


