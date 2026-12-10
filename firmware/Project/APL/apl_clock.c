#include "includes.h"

Clock_TimeTypeDef current_clock;

/* sin(0..90 deg) * 1000, integer. */
static const uint16_t sin_q1000[91] =
{
  0,   17,  35,  52,  70,  87,  105, 122, 139, 156,
  174, 191, 208, 225, 242, 259, 276, 292, 309, 326,
  342, 358, 375, 391, 407, 423, 438, 454, 469, 485,
  500, 515, 530, 545, 559, 574, 588, 602, 616, 629,
  643, 656, 669, 682, 695, 707, 719, 731, 743, 755,
  766, 777, 788, 799, 809, 819, 829, 839, 848, 857,
  866, 875, 883, 891, 899, 906, 914, 921, 927, 934,
  940, 946, 951, 956, 961, 966, 970, 974, 978, 982,
  985, 988, 990, 993, 995, 996, 998, 999, 999, 1000,
  1000
};

/* returns sin(deg) * 1000, deg in 0..359 (wraps). used for clock tick coordinate math */
static int32_t apl_clock_isin(uint16_t deg)
{
  deg %= 360;
  if(deg <= 90 ) return  sin_q1000[deg];
  if(deg <= 180) return  sin_q1000[180 - deg];
  if(deg <= 270) return -(int32_t)sin_q1000[deg - 180];
  if(deg <= 360) return -(int32_t)sin_q1000[360 - deg];
  return 0;
}

static int32_t apl_clock_icos(uint16_t deg)
{
  return apl_clock_isin(deg + 90);
}

/* The clock counts up from the init time using the 1 Hz tick */
void apl_clock_init(void)
{
  current_clock.year   = 2026;
  current_clock.month  = 12;
  current_clock.day    = 10;
  current_clock.hour   = 9;
  current_clock.minute = 0;
  current_clock.second = 0;
}

static uint8_t apl_clock_days_in_month(uint16_t year, uint8_t month)
{
  static const uint8_t dim[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
  if(month == 2)
  {
    if((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
      return 29;
  }
  return dim[month - 1];
}

void apl_clock_tick(void)
{
  current_clock.second++;
  if(current_clock.second >= 60) { current_clock.second = 0; current_clock.minute++; }
  if(current_clock.minute >= 60) { current_clock.minute = 0; current_clock.hour++;   }
  if(current_clock.hour   >= 24) { current_clock.hour   = 0; current_clock.day++;    }
  if(current_clock.day > apl_clock_days_in_month(current_clock.year, current_clock.month))
  {
    current_clock.day = 1;
    current_clock.month++;
  }
  if(current_clock.month   > 12) { current_clock.month  = 1; current_clock.year++;   }
}

void apl_clock_draw(void)
{
  const uint16_t cx = 31;
  const uint16_t cy = 31;
  const uint8_t  R  = 27;   /* dial radius */
  uint16_t ang;
  int16_t x, y;
  uint8_t i;

  apl_led_matrix_clear(0);

  /* dial outline */
  apl_led_matrix_draw_circle(cx, cy, R, 1);

  /* 12 hour tick marks */
  for(i = 0; i < 12; i++)
  {
    int16_t x1, y1, x2, y2;
    ang = (uint16_t)i * 30;
    x1 = (int16_t)(cx + ((int32_t)(R - 2) * apl_clock_isin(ang)) / 1000);
    y1 = (int16_t)(cy - ((int32_t)(R - 2) * apl_clock_icos(ang)) / 1000);
    x2 = (int16_t)(cx + ((int32_t)(R - 5) * apl_clock_isin(ang)) / 1000);
    y2 = (int16_t)(cy - ((int32_t)(R - 5) * apl_clock_icos(ang)) / 1000);
    apl_led_matrix_draw_line(x1, y1, x2, y2, 1);
  }

  /* center cap */
  apl_led_matrix_fill_rect(cx - 1, cy - 1, 3, 3, 1);

  /* hour hand (shortest) */
  ang = (current_clock.hour % 12) * 30 + current_clock.minute / 2;
  x = (int16_t)(cx + ((int32_t)14 * apl_clock_isin(ang)) / 1000);
  y = (int16_t)(cy - ((int32_t)14 * apl_clock_icos(ang)) / 1000);
  apl_led_matrix_draw_line(cx, cy, x, y, 1);

  /* minute hand */
  ang = current_clock.minute * 6 + current_clock.second / 10;
  x = (int16_t)(cx + ((int32_t)20 * apl_clock_isin(ang)) / 1000);
  y = (int16_t)(cy - ((int32_t)20 * apl_clock_icos(ang)) / 1000);
  apl_led_matrix_draw_line(cx, cy, x, y, 1);

  /* second hand (longest) */
  ang = current_clock.second * 6;
  x = (int16_t)(cx + ((int32_t)23 * apl_clock_isin(ang)) / 1000);
  y = (int16_t)(cy - ((int32_t)23 * apl_clock_icos(ang)) / 1000);
  apl_led_matrix_draw_line(cx, cy, x, y, 1);
}

