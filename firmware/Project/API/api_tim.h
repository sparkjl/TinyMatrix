#ifndef __API_TIM_H_
#define __API_TIM_H_

#define TOTAL_005MS_TIMERS      (uint8_t)(10u)

#define clock_005ms       timer_005ms[0]
#define STM_005ms_01      timer_005ms[1]
#define STM_005ms_02      timer_005ms[2]
#define STM_005ms_03      timer_005ms[3]
#define STM_005ms_04      timer_005ms[4]
#define STM_005ms_05      timer_005ms[5]
#define STM_005ms_06      timer_005ms[6]
#define STM_005ms_07      timer_005ms[7]
#define STM_005ms_08      timer_005ms[8]
#define STM_005ms_09      timer_005ms[9]

#define TOTAL_100MS_TIMERS      (uint8_t)(10u)

#define clock_100ms       timer_100ms[0]
#define STM_100ms_01      timer_100ms[1]
#define STM_100ms_02      timer_100ms[2]
#define STM_100ms_03      timer_100ms[3]
#define STM_100ms_04      timer_100ms[4]
#define STM_100ms_05      timer_100ms[5]
#define STM_100ms_06      timer_100ms[6]
#define STM_100ms_07      timer_100ms[7]
#define STM_100ms_08      timer_100ms[8]
#define STM_100ms_09      timer_100ms[9]

#define TOTAL_01SEC_TIMERS      (uint8_t)(10u)

#define clock_01sec       timer_01sec[0]
#define STM_01sec_01      timer_01sec[1]
#define STM_01sec_02      timer_01sec[2]
#define STM_01sec_03      timer_01sec[3]
#define STM_01sec_04      timer_01sec[4]
#define STM_01sec_05      timer_01sec[5]
#define STM_01sec_06      timer_01sec[6]
#define STM_01sec_07      timer_01sec[7]
#define STM_01sec_08      timer_01sec[8]
#define STM_01sec_09      timer_01sec[9]

#define TOTAL_01MIN_TIMERS      (uint8_t)(10u)

#define clock_01min       timer_01min[0]
#define STM_01min_01      timer_01min[1]
#define STM_01min_02      timer_01min[2]
#define STM_01min_03      timer_01min[3]
#define STM_01min_04      timer_01min[4]
#define STM_01min_05      timer_01min[5]
#define STM_01min_06      timer_01min[6]
#define STM_01min_07      timer_01min[7]
#define STM_01min_08      timer_01min[8]
#define STM_01min_09      timer_01min[9]

extern uint8_t timer_005ms [TOTAL_005MS_TIMERS];
extern uint8_t timer_100ms [TOTAL_100MS_TIMERS];
extern uint8_t timer_01sec [TOTAL_01SEC_TIMERS];
extern uint8_t timer_01min [TOTAL_01MIN_TIMERS];

extern TIM_HandleTypeDef htim2;
extern volatile uint8_t tim2_is_up;

void api_tim_tick(void);
void api_tim_start(void);
void api_tim_stop(void);
void api_tim_handle(void);

#endif /* __API_TIM_H_ */

