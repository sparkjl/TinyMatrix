#ifndef __APL_LED_MATRIX_H_
#define __APL_LED_MATRIX_H_

extern uint8_t  led_matrix_shift_enable;

void apl_led_matrix_write_pixel(uint16_t x, uint16_t y, uint8_t color);
uint8_t apl_led_matrix_read_pixel(uint16_t x, uint16_t y);
void apl_led_matrix_left_shift(uint16_t y, uint16_t height, uint16_t count);

void apl_led_matrix_clear(uint8_t color);
void apl_led_matrix_draw_line(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint8_t color);
void apl_led_matrix_draw_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint8_t color);
void apl_led_matrix_fill_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint8_t color);
void apl_led_matrix_draw_circle(uint16_t x0, uint16_t y0, uint16_t r, uint8_t color);
void apl_led_matrix_draw_bitmap(uint16_t x, uint16_t y, const uint8_t *bitmap, uint16_t w, uint16_t h, uint8_t color);
void apl_led_matrix_draw_demo(void);

#endif /* __APL_LED_MATRIX_H_ */

