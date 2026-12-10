#ifndef __APL_KEY_MENU_H_
#define __APL_KEY_MENU_H_

typedef enum
{
  Menu_R,

  Menu_M,
  Menu_1,
  Menu_2,
  Menu_3,
  Menu_4,
  Menu_5,

  Menu_1_1,
  Menu_4_1,
  Menu_4_2,
  Menu_5_1,
  Menu_5_2,

} Menu_StateTypeDef;

static Menu_StateTypeDef menu_state;
static uint8_t menu_item;
static uint8_t key_value;

void apl_menu_init(void);
void apl_menu_handle(void);
void apl_menu_r_callback(void);
void apl_menu_r_display(uint8_t page);
void apl_menu_m_callback(void);
void apl_menu_m_display(uint8_t page);
void apl_menu_1_callback(void);
void apl_menu_1_display(uint8_t page);
void apl_menu_2_callback(void);
void apl_menu_2_display(uint8_t page);
void apl_menu_4_callback(void);
void apl_menu_4_display(uint8_t page);
void apl_menu_5_callback(void);
void apl_menu_5_display(uint8_t page);
void apl_menu_5_1_callback(void);
void apl_menu_5_1_display(uint8_t page);
void apl_menu_5_2_callback(void);
void apl_menu_5_2_display(uint8_t page);
void apl_menu_periodic_1hz(void);
void apl_menu_frame_boundary(void);
void apl_menu_1_1_callback(void);
void apl_menu_1_1_display(uint8_t page);
void apl_menu_4_1_callback(void);
void apl_menu_4_1_display(uint8_t page);
void apl_menu_4_2_callback(void);
void apl_menu_4_2_display(uint8_t page);

#endif /* __APL_KEY_MENU_H_ */

