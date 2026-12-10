#ifndef __APL_CLOCK_H_
#define __APL_CLOCK_H_

#include "stm32f1xx_hal.h"

/* clock starts from a fixed value at power-up 
and is advanced by apl_clock_tick() once per second. */
typedef struct
{
  uint16_t year;
  uint8_t  month;
  uint8_t  day;
  uint8_t  hour;
  uint8_t  minute;
  uint8_t  second;
} Clock_TimeTypeDef;

extern Clock_TimeTypeDef current_clock;

void apl_clock_init(void);
void apl_clock_tick(void);
void apl_clock_draw(void);

#endif /* __APL_CLOCK_H_ */

