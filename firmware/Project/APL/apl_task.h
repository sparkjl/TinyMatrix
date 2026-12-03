#ifndef __APL_TASK_H_
#define __APL_TASK_H_

#define STM_MatrixShift     STM_005ms_02
#define STM_FontHandle      STM_005ms_03
#define STM_MatrixBlink     STM_01sec_02

#ifdef osCMSIS_KERNEL
extern osThreadId defaultTaskHandle;
extern osSemaphoreId pSemaphoreHandle_DisplayRefresh;

void TaskMainHandle(void const * argument);
void TaskDisplayHandle(void const * argument);
void TaskSysDataHandle(void const * argument);
void TaskDiscreteIO(void const * argument);
void TaskComMessage(void const * argument);

void StartPreTask(void);

#else /* osCMSIS_KERNEL */
void Task_Handle(void);
void Task_Start(void);

void Task_SysdataHandle(void);
void Task_MatrixDisplay(void);
void Task_MatrixTest(void);
void Task_LED1(void);
void Task_KeyScan(void);
void Task_MatrixBlink(void);
void Task_MatrixShift(void);
void Task_MenuHandle(void);
void Task_FontHandle(void);
void Task_UartTx(void);

#endif /* osCMSIS_KERNEL */

#endif /* __APL_TASK_H_ */

