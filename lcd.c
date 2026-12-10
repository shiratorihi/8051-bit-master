#include "lcd.h"
#include "music.h"
#include "ui.h"

#define LCD_IO P3
#define LCD_BUSYFLAG P37

#define LCD_RS P15
#define LCD_RW P16
#define LCD_EN P17

/*
   EN high duration should be at least 450 ns according to datasheet.
   When clock freq == 12 MHz with 12T mode, one machine cycle is 1us,
   so no extra nops required.
*/

unsigned char lcd_buffer[32];
unsigned char strbuf[12];

bit lcd_check_busy() {
    bit busy_flag;
    LCD_IO = 0xFF; // Prepare to read from io
    LCD_RS = 0;
    LCD_RW = 1;
    LCD_EN = 1;
    busy_flag = LCD_BUSYFLAG;
    LCD_EN = 0;
    return busy_flag;
}

void lcd_write_command(unsigned char lcd_command) {
    while (lcd_check_busy());
    LCD_RS = 0;
    LCD_RW = 0;
    LCD_IO = lcd_command;
    LCD_EN = 1;
    LCD_EN = 0;
}

void lcd_write_data(unsigned char lcd_data) {
    while (lcd_check_busy());
    LCD_RS = 1;
    LCD_RW = 0;
    LCD_IO = lcd_data;
    LCD_EN = 1;
    LCD_EN = 0;
}

void lcd_init() {
    unsigned char i;
    LCD_RS = 0;
    LCD_RW = 0;
    LCD_EN = 0;
    lcd_write_command(0x38); // 8-bit mode, 2 lines, 5x8 font
    lcd_write_command(0x0C); // Display on, cursor off, blink off
    lcd_write_command(0x06); // Cursor increment mode, display shift off
    lcd_write_command(0x01); // Clear screen
    
    for (i = 0; i < 32; i++) lcd_buffer[i] = ' ';
}

void display_add_element(unsigned char *str, unsigned char pos, bit align) {
    unsigned char i;
    unsigned char len = 0;
    while (str[len] != '\0') len++;
    if (len > 12) len = 12;
    
    if (align == 0) {
        for (i = 0; i < len; i++) {
            if (str[i]) lcd_buffer[pos + i] = str[i];
        }
    }
    else {
        for (i = 0; i < len; i++) {
            if (str[i]) lcd_buffer[pos - len + 1 + i] = str[i];
        }
    }
}

void display_update() {
    unsigned char i;
    lcd_write_command(0x80); // Change cursor to start of line 1
    for (i = 0; i < 16; i++) lcd_write_data(lcd_buffer[i]);
    lcd_write_command(0xC0); // Change cursor to start of line 2
    for (i = 16; i < 32; i++) lcd_write_data(lcd_buffer[i]);
}

unsigned char uitos(unsigned int num, unsigned char *str) {
    unsigned char tmp[6];
    unsigned char i = 0, j = 0;
    if (num == 0) {
        str[0] = '0';
        str[1] = '\0';
        return 1;
    }
    while (num) {
        tmp[i++] = '0' + (num % 10);
        num /= 10;
    }
    while (i) str[j++] = tmp[--i];
    str[j] = '\0';
    return j;
}

void uctoast(unsigned char num, unsigned char *str) {
    unsigned char i = 0;
    while (num) {
        str[i] = '*';
        i++;
        num--;
    }
    str[i] = '\0';
}

void lcd_tick() {
    unsigned char i;
    for (i = 0; i < 32; i++) lcd_buffer[i] = ' ';
    switch (ui_status) {
        case UI_MENU:
            display_add_element("#0 |", 0, 0);
            uitos(selected_music_id + 1, strbuf);
            display_add_element(strbuf, 2, 1);
            
            display_add_element(music_entry[selected_music_id].music_name, 4, 0);
            
            uctoast(music_entry[selected_music_id].difficulty, strbuf);
            display_add_element(strbuf, 16, 0);
            
            uitos(music_entry[selected_music_id].music_bpm, strbuf);
            display_add_element(strbuf, 26, 0);
            display_add_element("BPM", 31, 1);
            
            break;
        case UI_PLAYING:
            display_add_element("#0 |", 0, 0);
            uitos(selected_music_id, strbuf);
            display_add_element(strbuf, 2, 1);
            
            display_add_element(music_entry[selected_music_id].music_name, 4, 0);
            
            switch (music_status) {
                case MUSIC_END: display_add_element("Ended", 16, 0); break;
                //case MUSIC_PAUSE: display_add_element("Pause", 16, 0); break;
                case MUSIC_PAUSING: display_add_element("Paused", 16, 0); break;
                //case MUSIC_RESUME: display_add_element("Resume", 16, 0); break;
                case MUSIC_PLAYING: display_add_element("Playin", 16, 0); break;
                //case MUSIC_START: display_add_element("Start", 16, 0); break;
            }
            
            display_add_element("0000/0000", 23, 0);
            uitos(music_progress, strbuf);
            display_add_element(strbuf, 26, 1);
            uitos(music_entry[selected_music_id].music_len, strbuf);
            display_add_element(strbuf, 31, 1);
            
            break;
    }
    
    display_update();
}