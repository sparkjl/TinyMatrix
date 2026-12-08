#include "includes.h"

uint8_t  led_matrix_shift_enable = pdTRUE;

void apl_led_matrix_write_pixel(uint16_t x, uint16_t y, uint8_t color)
{
  uint32_t index = 0;
  uint8_t  mask = 0;
  
  if((x >= HUB75_PANEL_WIDTH) || (y >= HUB75_PANEL_HEIGHT))
    return;

  index = x / 8 + y * (HUB75_PANEL_WIDTH/8);
  mask  = 0x80 >> (x % 8);
  
  if(color)
    hub75_buff[index] |= mask;
  else
    hub75_buff[index] &= ~mask;

  return;
}

uint8_t apl_led_matrix_read_pixel(uint16_t x, uint16_t y)
{
  uint32_t index = 0;
  uint8_t  mask = 0;
  uint8_t  color = 0;

  if((x >= HUB75_PANEL_WIDTH) || (y >= HUB75_PANEL_HEIGHT))
    return 0;

  index = x / 8 + y * (HUB75_PANEL_WIDTH/8);
  mask  = 0x80 >> (x % 8);
  
  if(hub75_buff[index] & mask)
    color = 1;
  else
    color = 0;

  return color;
}

void apl_led_matrix_clear(uint8_t color)
{
  uint32_t i = 0;
  uint8_t v = color ? 0xFFU : 0x00U;
  for(i = 0; i < sizeof(hub75_buff); i++)
    hub75_buff[i] = v;
}

void apl_led_matrix_draw_line(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint8_t color)
{
  int16_t dx = (int16_t)((x1 > x0) ? (x1 - x0) : (x0 - x1));
  int16_t dy = (int16_t)((y1 > y0) ? (y1 - y0) : (y0 - y1));
  int16_t sx = (x0 < x1) ? 1 : -1;
  int16_t sy = (y0 < y1) ? 1 : -1;
  int16_t err = dx - dy;
  int16_t e2;
  uint16_t x = x0;
  uint16_t y = y0;

  for(;;)
  {
    apl_led_matrix_write_pixel(x, y, color);
    if(x == x1 && y == y1)
      break;
    e2 = 2 * err;
    if(e2 > -dy)
    {
      err -= dy;
      x = (uint16_t)((int16_t)x + sx);
    }
    if(e2 < dx)
    {
      err += dx;
      y = (uint16_t)((int16_t)y + sy);
    }
  }
}

void apl_led_matrix_draw_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint8_t color)
{
  if(w == 0U || h == 0U)
    return;
  apl_led_matrix_draw_line(x,         y,         x + w - 1U, y,          color);
  apl_led_matrix_draw_line(x,         y + h - 1, x + w - 1U, y + h - 1U, color);
  apl_led_matrix_draw_line(x,         y,         x,          y + h - 1U, color);
  apl_led_matrix_draw_line(x + w - 1, y,         x + w - 1U, y + h - 1U, color);
}

void apl_led_matrix_fill_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint8_t color)
{
  uint16_t yy, xx;
  for(yy = 0; yy < h; yy++)
    for(xx = 0; xx < w; xx++)
      apl_led_matrix_write_pixel(x + xx, y + yy, color);
}

void apl_led_matrix_draw_circle(uint16_t x0, uint16_t y0, uint16_t r, uint8_t color)
{
  int16_t f = 1 - (int16_t)r;
  int16_t ddF_x = 0;
  int16_t ddF_y = -2 * (int16_t)r;
  int16_t x = 0;
  int16_t y = (int16_t)r;

  apl_led_matrix_write_pixel(x0,       y0 + r,   color);
  apl_led_matrix_write_pixel(x0,       y0 - r,   color);
  apl_led_matrix_write_pixel(x0 + r,   y0,       color);
  apl_led_matrix_write_pixel(x0 - r,   y0,       color);

  while(x < y)
  {
    if(f >= 0)
    {
      y--;
      ddF_y += 2;
      f += ddF_y;
    }
    x++;
    ddF_x += 2;
    f += ddF_x + 1;

    apl_led_matrix_write_pixel(x0 + x, y0 + y, color);
    apl_led_matrix_write_pixel(x0 - x, y0 + y, color);
    apl_led_matrix_write_pixel(x0 + x, y0 - y, color);
    apl_led_matrix_write_pixel(x0 - x, y0 - y, color);
    apl_led_matrix_write_pixel(x0 + y, y0 + x, color);
    apl_led_matrix_write_pixel(x0 - y, y0 + x, color);
    apl_led_matrix_write_pixel(x0 + y, y0 - x, color);
    apl_led_matrix_write_pixel(x0 - y, y0 - x, color);
  }
}

void apl_led_matrix_draw_bitmap(uint16_t x, uint16_t y, const uint8_t *bitmap, uint16_t w, uint16_t h, uint8_t color)
{
  uint16_t row, col;
  uint16_t bytes_per_row = (w + 7U) / 8U;

  for(row = 0; row < h; row++)
  {
    for(col = 0; col < w; col++)
    {
      uint16_t bi = row * bytes_per_row + (col / 8U);
      if(bitmap[bi] & (0x80U >> (col % 8U)))
        apl_led_matrix_write_pixel(x + col, y + row, color);
    }
  }
}

void apl_led_matrix_draw_demo(void)
{
  apl_led_matrix_clear(0);
  apl_led_matrix_draw_rect(0, 0, HUB75_PANEL_WIDTH, HUB75_PANEL_HEIGHT, 1);
  apl_led_matrix_draw_circle(HUB75_PANEL_WIDTH / 2, HUB75_PANEL_HEIGHT / 2, 20, 1);
  apl_led_matrix_draw_line(0, 0, HUB75_PANEL_WIDTH - 1, HUB75_PANEL_HEIGHT - 1, 1);
  apl_led_matrix_draw_line(HUB75_PANEL_WIDTH - 1, 0, 0, HUB75_PANEL_HEIGHT - 1, 1);
  apl_led_matrix_fill_rect(2, 2, 6, 6, 1);
}

void apl_led_matrix_left_shift(uint16_t y, uint16_t height, uint16_t count)
{
  uint16_t y0 = y;
  uint16_t i  = 0;
  
  while(count--)
  {
    y = y0;
    while(y < (y0 + height))
    {
      for(i=0; i<HUB75_PANEL_WIDTH/8; i++)
      {
        if(i < HUB75_PANEL_WIDTH/8-1)
          hub75_buff[y*HUB75_PANEL_WIDTH/8+i] = (hub75_buff[y*HUB75_PANEL_WIDTH/8+i] << 1) | (hub75_buff[y*HUB75_PANEL_WIDTH/8+i+1] >> 7);
        else
          hub75_buff[y*HUB75_PANEL_WIDTH/8+i] = (hub75_buff[y*HUB75_PANEL_WIDTH/8+i] << 1);
      }

      y++;
      if(y >= HUB75_PANEL_HEIGHT)
        break;
    }
  }
}

