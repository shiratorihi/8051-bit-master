#ifndef __LCD_H__
#define __LCD_H__
#endif

#include <STC89C5xRC.H>

extern unsigned char lcd_scroll_phase, lcd_scroll_phase_counter;

void lcd_init();
void display_update();

void lcd_tick();