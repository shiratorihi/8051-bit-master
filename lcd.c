#include "lcd.h"
#include "music.h"
#include "gameplay.h"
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

unsigned char lcd_scroll_phase, lcd_scroll_phase_counter;

code mode_entry_t mode_entry[] = {
    {"Rhythm Game Mode",
    "Play rhythm games, aiming for score.",
    UI_GAME_MENU},
    {"Appreciate Mode",
    "Listen to different songs.",
    UI_APPR_MENU
    }
};

code unsigned char title_text[] = {'8', '0', '5', '1', '-', 'B', 'i', 't', '-', 'M', 'a', 's', 't', 'e', 'r', ' '};
code unsigned char ver_text[] = {'v', '0', '.', '1', '|'};
code unsigned char subtitle_text[] = {'P', 'r', 'e', 's', 's', ' ', 'S', 'T', 'A', 'R', 'T'};

code unsigned char modesel_text[] = {'S', 'e', 'l', 'e', 'c', 't', ' ', 'M', 'o', 'd', 'e'};

code unsigned char numbering_text[] = {'#', '0', ' ', '|'};
code unsigned char bpm_text[] = {'B', 'P', 'M'};
code unsigned char ticks_text[] = {'T', 'i', 'c', 'k', 's'};
code unsigned char ended_text[] = {'E', 'n', 'd', 'e', 'd', ' '};
code unsigned char paused_text[] = {'P', 'a', 'u', 's', 'e', 'd'};
code unsigned char playin_text[] = {'P', 'l', 'a' ,'y', 'i', 'n'};
code unsigned char progressing_text[] = {'0', '0', '0', '0', '/', '0', '0', '0'};

code unsigned char judge_table_text[] = {'G', 'o', 'o', 'd', ' ', 'O', 'K', ' ', 'B', 'a', 'd', ' ', 'M', 'i', 's', 's'};

code unsigned char result_text[] = {'R', 'e', 's', 'u', 'l', 't', 's', ':'};
code unsigned char summary_text[] = {'G', ' ', ' ', ' ', 'K', ' ', ' ', ' ', 'B', ' ', ' ', ' ', 'M', ' ', ' ', ' '};
code unsigned char score_text[] = {'S', 'c', 'o', 'r', 'e', ':'};
code unsigned char maxcombo_text[] = {'M', 'a', 'x', ' ', 'C', 'o', 'm', 'b', 'o', ':'};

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
    //LCD_RS = 0;
    //LCD_RW = 0;
    LCD_EN = 0;
    lcd_write_command(0x38); // 8-bit mode, 2 lines, 5x8 font
    lcd_write_command(0x0C); // Display on, cursor off, blink off
    //lcd_write_command(0x06); // Cursor increment mode, display shift off
    lcd_write_command(0x01); // Clear screen
    
    //lcd_scroll_phase = 0;
    //lcd_scroll_phase_counter = 0;
}

void display_add_element(unsigned char pos, unsigned char code *str, unsigned char len, bit align) {
    unsigned char i;
    bit line = pos >> 4;
    pos = pos & 0x0F;
    if (align && len) pos -= (len - 1);

    lcd_write_command(0x80 + (line * 0x40) + pos);
    //lcd_write_command(0x06); // No longer needs to modify cursor dir

    for (i = 0; i < len; i++) lcd_write_data(str[i]);
}

void uitos_add_element(unsigned char pos, unsigned int num) {
    bit line = pos >> 4;
    pos = pos & 0x0F;
    lcd_write_command(0x80 + (line * 0x40) + pos); // Set cursor pos
    
    if (num == 0) {
        lcd_write_data('0');
        return;
    }
    
    lcd_write_command(0x04); // Set cursor dec, shift off
    while (num) {
        lcd_write_data('0' + (num % 10));
        num /= 10;
    }
    lcd_write_command(0x06); // Set cursor inc, shift off
}

void uctoast_add_element(unsigned char pos, unsigned char num) {
    bit line = pos >> 4;
    pos = pos & 0x0F;
    lcd_write_command(0x80 + (line * 0x40) + pos); // Set cursor pos
    
    while (num) {
        lcd_write_data('*');
        num--;
    }
}

void str_scroll_add_element(unsigned char pos, unsigned char code *str, unsigned char outlen, unsigned char phase) {
    unsigned char inlen = 0;
    unsigned char diff, i, offset_phase;
    
    bit line = pos >> 4;
    pos = pos & 0x0F;
    lcd_write_command(0x80 + (line * 0x40) + pos); // Set cursor pos
    
    while (str[inlen] != '\0') inlen++;
    
    if (inlen <= outlen) {
        for (i = 0; i < inlen; i++) lcd_write_data(str[i]);
        for (i = inlen; i < outlen; i++) lcd_write_data(' ');
    }
    else {
        diff = inlen - outlen;
        offset_phase = phase % (diff + 1 + 8);
        if (offset_phase < 4) {
            for (i = 0; i < outlen; i++) {
                lcd_write_data(str[i]);
            }
        }
        else if (offset_phase > diff + 4) {
            for (i = 0; i < outlen; i++) {
                lcd_write_data(str[i + diff]);
            }
        }
        else {
            for (i = 0; i < outlen; i++) {
                lcd_write_data(str[i + offset_phase - 4]);
            }
        }
    }
}

void lcd_tick() {
    unsigned char i;

    switch (ui_status) {
        case UI_TITLE:
            if (entering_new_ui) {
                display_add_element(0, title_text, 16, 0);
                display_add_element(16, ver_text, 5, 0);
            }
            if (lcd_scroll_phase & 2) {
                lcd_write_command(0xC5); // Set cursor pos
                for (i = 0; i < 11; i++) {
                    lcd_write_data(' ');
                }
            } else {
                display_add_element(21, subtitle_text, 11, 0);
            }
            break;
        case UI_MODE_SELECT:
            str_scroll_add_element(0, mode_entry[selected_id].mode_name, 16, lcd_scroll_phase);
            str_scroll_add_element(16, mode_entry[selected_id].mode_intro, 16, lcd_scroll_phase);
            break;
        case UI_GAME_MENU:
            if (entering_new_ui) {
                display_add_element(0, numbering_text, 4, 0);
                display_add_element(31, bpm_text, 3, 1);
                
                lcd_write_command(0x81); // Set cursor pos
                lcd_write_data('0');
                uitos_add_element(2, selected_id + 1);
                
                //for (i = 16; i < 26; i++) lcd_buffer[i] = ' '; // Now 16-27
                lcd_write_command(0xC0); // Set cursor pos
                for (i = 0; i < 11; i++) {
                    lcd_write_data(' ');
                }
                uctoast_add_element(16, music_entry[selected_id].difficulty);
                
                uitos_add_element(28, music_entry[selected_id].music_bpm);
            }
            
            str_scroll_add_element(4, music_entry[selected_id].music_name, 12, lcd_scroll_phase);
            
            break;
        case UI_APPR_MENU:
            if (entering_new_ui) {
                display_add_element(0, numbering_text, 4, 0);
                display_add_element(31, bpm_text, 3, 1);
                lcd_write_command(0x81); // Set cursor pos
                lcd_write_data('0');
                uitos_add_element(2, selected_id + 1);
                lcd_write_command(0xC0); // Set cursor pos
                for (i = 0; i < 11; i++) {
                    lcd_write_data(' ');
                }
                uitos_add_element(19, music_entry[selected_id].music_len);
                display_add_element(20, ticks_text, 5, 0);
                uitos_add_element(28, music_entry[selected_id].music_bpm);
            }
            
            str_scroll_add_element(4, music_entry[selected_id].music_name, 12, lcd_scroll_phase);
            
            break;
        case UI_GAME_PLAYING:
            if (entering_new_ui) {
                display_add_element(0, judge_table_text, 16, 0);
                lcd_write_command(0xC0);
                for (i = 0; i < 16; i++){
                    lcd_write_data(' ');
                }
            }
            
            if (score_update) {
                score_update = 0;
                uitos_add_element(18, good_count);
                uitos_add_element(22, ok_count);
                uitos_add_element(26, bad_count);
                uitos_add_element(30, miss_count);
            }
            break;
        case UI_GAME_RESULT:
            if (entering_new_ui) {
                set_bpm(BPM_57);
            }
            lcd_write_command(0x80);
            for (i = 0; i < 16; i++){
                lcd_write_data(' ');
            }
            lcd_write_command(0xC0);
            for (i = 0; i < 16; i++){
                lcd_write_data(' ');
            }
            if (lcd_scroll_phase % 2) {
                display_add_element(0, result_text, 8, 0);
                display_add_element(16, summary_text, 16, 0);
                uitos_add_element(19, good_count);
                uitos_add_element(23, ok_count);
                uitos_add_element(27, bad_count);
                uitos_add_element(31, miss_count);
            } else {
                display_add_element(0, score_text, 6, 0);
                display_add_element(16, maxcombo_text, 10, 0);
                uitos_add_element(15, score);
                uitos_add_element(31, max_combo);
            }
            break;
        case UI_APPR_PLAYING:
            if (entering_new_ui) {
                display_add_element(0, numbering_text, 4, 0);
                lcd_write_command(0x81); // Set cursor pos
                lcd_write_data('0');
                uitos_add_element(2, selected_id + 1);
                
                display_add_element(23, progressing_text, 8, 0);
                uitos_add_element(31, music_entry[selected_id].music_len);
                display_add_element(16, playin_text, 6, 0);
                //lcd_buffer[22] = ' ';
                lcd_write_command(0xC6); // Set cursor pos
                lcd_write_data(' ');
            }
            
            str_scroll_add_element(4, music_entry[selected_id].music_name, 12, lcd_scroll_phase);
            
            switch (music_status) {
                case MUSIC_END: display_add_element(16, ended_text, 6, 0); break;
                case MUSIC_PAUSE:
                    display_add_element(16, paused_text, 6, 0);
                    display_add_element(23, progressing_text, 3, 0);
                    uitos_add_element(26, music_progress);
                    break;
                case MUSIC_RESUME: display_add_element(16, playin_text, 6, 0); break;
                case MUSIC_PLAYING:
                    display_add_element(23, progressing_text, 3, 0);
                    uitos_add_element(26, music_progress);
                    break;
                case MUSIC_START: display_add_element(16, playin_text, 6, 0); break;
            }
            break;
    }
    
    lcd_scroll_phase_counter++;
    if (lcd_scroll_phase_counter >> 4) {
        lcd_scroll_phase_counter = 0;
        lcd_scroll_phase++;
    }
}