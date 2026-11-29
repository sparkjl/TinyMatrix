#include "includes.h"

System_DataTypeDef  sys_data;

static uint32_t sys_data_pre_crc = 0;

static uint32_t apl_sys_data_calc_crc(void)
{
  const uint8_t *p_data = (const uint8_t *)&sys_data;
  uint32_t       crc = 0xFFFFFFFFu;

  for(uint32_t i=0; i<sizeof(sys_data); i++)
  {
    crc ^= p_data[i];
    for(uint8_t bit=0; bit<8; bit++)
    {
      if(crc & 0x00000001u)
        crc = (crc >> 1) ^ 0xEDB88320u;
      else
        crc >>= 1;
    }
  }

  return ~crc;
}

void apl_sys_data_read(void)
{
  bsp_w25qx_read((uint8_t *)&sys_data, SYS_DATA_ADDR, sizeof(sys_data));

  if(sys_data.initial_code != 0xAB54EF96)
  {
    sys_data.initial_code = 0xAB54EF96;
    strcpy((char*)sys_data.product_SN, SYS_PRODUCT_SN);
    strcpy((char*)sys_data.firmware_SN, SYS_FIRMWARE_SN);
    sys_data.display_color = HUB75_Color_Pink;
    sys_data.display_mode = 1;
    sys_data.display_language = 1;
    sys_data.font_size = 16;

    strcpy((char*)sys_data.font_text[0], "1st line display text: ");
    strcpy((char*)sys_data.font_text[1], "2nd line display text: ");
    strcpy((char*)sys_data.font_text[2], "3rd line display text: ");
    strcpy((char*)sys_data.font_text[3], "4th line display text: ");
    strcpy((char*)sys_data.font_text[4], "5th line display text: ");
    strcpy((char*)sys_data.font_text[5], "6th line display text: ");

    sys_data.display_freq = 900;
    sys_data.shift_period = 100;
    bsp_w25qx_write_sector((uint8_t *)&sys_data, SYS_DATA_ADDR, sizeof(sys_data));
  }

  sys_data_pre_crc = apl_sys_data_calc_crc();

  hub75_color = sys_data.display_color;
  if(hub75_color == HUB75_Color_Black)
    hub75_blink = 1;
  else
    hub75_blink = 0;
}

void apl_sys_data_write(void)
{
  bsp_w25qx_write_sector((uint8_t *)&sys_data, SYS_DATA_ADDR, sizeof(sys_data));

  sys_data_pre_crc = apl_sys_data_calc_crc();
}

uint8_t apl_sys_data_changed(void)
{
  return (apl_sys_data_calc_crc() != sys_data_pre_crc) ? 1 : 0;
}

