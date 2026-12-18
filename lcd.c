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
unsigned char strbuf[16];

unsigned char lcd_scroll_phase, lcd_scroll_phase_counter;
//bit lcd_tickflag;

code unsigned char numbering_text[] = {'#', '0', ' ', '|'};
code unsigned char bpm_text[] = {'B', 'P', 'M'};
code unsigned char ended_text[] = {'E', 'n', 'd', 'e', 'd', ' '};
code unsigned char paused_text[] = {'P', 'a', 'u', 's', 'e', 'd'};
code unsigned char playin_text[] = {'P', 'l', 'a' ,'y', 'i', 'n'};
code unsigned char progressing_text[] = {'0', '0', '0', '0', '/', '0', '0', '0', '0'};

void lcd_wait_busy() {
    LCD_IO = 0xFF; // Prepare to read from io
    LCD_RS = 0;
    LCD_RW = 1;
    LCD_EN = 1;
    while (LCD_BUSYFLAG);
    LCD_EN = 0;
}

void lcd_write_command(unsigned char lcd_command) {
    lcd_wait_busy();
    LCD_RS = 0;
    LCD_RW = 0;
    LCD_IO = lcd_command;
    LCD_EN = 1;
    LCD_EN = 0;
}

void lcd_write_data(unsigned char lcd_data) {
    lcd_wait_busy();
    LCD_RS = 1;
    LCD_RW = 0;
    LCD_IO = lcd_data;
    LCD_EN = 1;
    LCD_EN = 0;
}

void lcd_init() {
    LCD_RS = 0;
    LCD_RW = 0;
    LCD_EN = 0;
    lcd_write_command(0x38); // 8-bit mode, 2 lines, 5x8 font
    lcd_write_command(0x0C); // Display on, cursor off, blink off
    lcd_write_command(0x06); // Cursor increment mode, display shift off
    lcd_write_command(0x01); // Clear screen
    
    lcd_scroll_phase = 0;
    lcd_scroll_phase_counter = 0;
}

void display_add_element_code(unsigned char code *str, unsigned char pos, unsigned char len, bit align) {
    unsigned char i;
    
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

void display_add_element_data(unsigned char pos, unsigned char len, bit align) {
    unsigned char i;
    
    if (align == 0) {
        for (i = 0; i < len; i++) {
            if (strbuf[i]) lcd_buffer[pos + i] = strbuf[i];
        }
    }
    else {
        for (i = 0; i < len; i++) {
            if (strbuf[i]) lcd_buffer[pos - len + 1 + i] = strbuf[i];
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

unsigned char uitos(unsigned int num) {
    unsigned char tmp[6];
    unsigned char i = 0, j = 0;
    if (num == 0) {
        strbuf[0] = '0';
        return 1;
    }
    while (num) {
        tmp[i++] = '0' + (num % 10);
        num /= 10;
    }
    while (i) strbuf[j++] = tmp[--i];
    return j;
}

void uctoast(unsigned char num) {
    unsigned char i = 0;
    while (num) {
        strbuf[i] = '*';
        i++;
        num--;
    }
}

void str_truncate_scroll(unsigned char code *strin, unsigned char outlen, unsigned char phase) {
    unsigned char inlen = 0;
    unsigned char diff, i, offset_phase;
    while (strin[inlen] != '\0') inlen++;
    
    if (inlen <= outlen) {
        for (i = 0; i < inlen; i++) strbuf[i] = strin[i];
        for (i = inlen; i < outlen; i++) strbuf[i] = ' ';
    }
    else {
        diff = inlen - outlen;
        offset_phase = phase % (diff + 1 + 8);
        if (offset_phase < 4) {
            for (i = 0; i < outlen; i++) {
                strbuf[i] = strin[i];
            }
        }
        else if (offset_phase > diff + 4) {
            for (i = 0; i < outlen; i++) {
                strbuf[i] = strin[i + diff];
            }
        }
        else {
            for (i = 0; i < outlen; i++) {
                strbuf[i] = strin[i + offset_phase - 4];
            }
        }
    }
}

void lcd_tick() {
    unsigned char i;

    switch (ui_status) {
        case UI_ENTER_MENU:
            display_add_element_code(numbering_text, 0, 4, 0);
            display_add_element_code(bpm_text, 31, 3, 1);
            ui_status = UI_MENU;
            break;
        case UI_MENU:
            lcd_buffer[1] = '0';
            display_add_element_data(2, uitos(selected_music_id + 1), 1);
            
            str_truncate_scroll(music_entry[selected_music_id].music_name, 12, lcd_scroll_phase);
            display_add_element_data(4, 12, 0);
            
            for (i = 16; i < 26; i++) lcd_buffer[i] = ' ';
            uctoast(music_entry[selected_music_id].difficulty);
            display_add_element_data(16, music_entry[selected_music_id].difficulty, 0);
            
            lcd_buffer[28] = ' ';
            display_add_element_data(26, uitos(music_entry[selected_music_id].music_bpm), 0);
            break;
        case UI_ENTER_PLAYING:
            display_add_element_code(progressing_text, 23, 9, 0);
            display_add_element_data(31, uitos(music_entry[selected_music_id].music_len), 1);
            display_add_element_code(playin_text, 16, 6, 0);
            lcd_buffer[22] = ' ';
            ui_status = UI_PLAYING;
            break;
        case UI_PLAYING:
            str_truncate_scroll(music_entry[selected_music_id].music_name, 16, lcd_scroll_phase);
            display_add_element_data(0, 16, 0);
            switch (music_status) {
                case MUSIC_END: display_add_element_code(ended_text, 16, 6, 0); break;
                case MUSIC_PAUSE: display_add_element_code(paused_text, 16, 6, 0); break;
                case MUSIC_RESUME: display_add_element_code(playin_text, 16, 6, 0); break;
                case MUSIC_START: display_add_element_code(playin_text, 16, 6, 0); break;
            }
            display_add_element_code(progressing_text, 23, 3, 0);
            display_add_element_data(26, uitos(music_progress), 1);
            break;
    }
    display_update();
    
    lcd_scroll_phase_counter++;
    if (lcd_scroll_phase_counter >= 20) {
        lcd_scroll_phase_counter = 0;
        lcd_scroll_phase++;
    }
}