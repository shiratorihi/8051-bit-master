#ifndef __LCD_H__
#define __LCD_H__
#endif

#include <STC89C5xRC.H>

extern unsigned char lcd_scroll_phase, lcd_scroll_phase_counter;

void lcd_init();
void display_add_element(unsigned char *str, unsigned char pos, unsigned char len, bit align);
void display_update();

unsigned char uitos(unsigned int num, unsigned char *str);
void uctoast(unsigned char num, unsigned char *str);

void lcd_tick();