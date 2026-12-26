#ifndef __LCD_H__
#define __LCD_H__

#include <STC89C5xRC.H>

#define MAX_MODE_ID 2

extern unsigned char lcd_scroll_phase, lcd_scroll_phase_counter;

typedef struct {
    unsigned char code *mode_name;
    unsigned char code *mode_intro;
    unsigned char mode_ui_id;
} mode_entry_t;

extern code mode_entry_t mode_entry[];

void lcd_init();
void display_update();

void lcd_tick();

#endif