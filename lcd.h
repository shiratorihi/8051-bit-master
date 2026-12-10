#ifndef __LCD_H__
#define __LCD_H__
#endif

#include <STC89C5xRC.H>

extern unsigned char lcd_buffer[32];
extern unsigned char strbuf[12];

void lcd_init();
void display_add_element(unsigned char *str, unsigned char pos, bit align);
void display_update();

unsigned char uitos(unsigned int num, unsigned char *str);
void uctoast(unsigned char num, unsigned char *str);

void lcd_tick();