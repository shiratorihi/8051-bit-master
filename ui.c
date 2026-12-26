#include "ui.h"
#include "lcd.h"
#include "key.h"
#include "music.h"
#include "buzzer2.h"
#include "chart.h"
#include "data.h"
#include "gameplay.h"
#include "at24c08.h"

#define MAGICNUM 0x51

unsigned char ui_status;
unsigned char selected_id, selected_mode_id, selected_music_id;
unsigned int saved_hi_score;
unsigned char saved_hi_rating;

unsigned char i2cbuf[4];
//bit saved;
bit entering_new_ui;

void ui_tick() {
    entering_new_ui = 0;
    if (ui_status == UI_STARTUP) {
        ui_status = UI_TITLE;
        current_music = music_list[TITLE_BGM_ID];
        music_status = MUSIC_START;
        entering_new_ui = 1;
    }
    if (ui_status == UI_GAME_PLAYING && music_status == MUSIC_ENDING) {
        if (score > saved_hi_score || rating > saved_hi_rating) {
            ui_status = UI_GAME_NEW_HI;
        } else ui_status = UI_GAME_RESULT;
        lcd_scroll_phase = 0;
        lcd_scroll_phase_counter = 0;
        entering_new_ui = 1;
    }
    if (ui_status == UI_GAME_SAVING) {
        if (lcd_scroll_phase >> 1) {
            i2cbuf[0] = MAGICNUM;
            at24c08_write(selected_id * 4, i2cbuf, 1);
            if (score > saved_hi_score) {
                i2cbuf[0] = score >> 8;
                i2cbuf[1] = (unsigned char)score;
                at24c08_write(selected_id * 4 + 1, i2cbuf, 2);
            }
            if (rating > saved_hi_rating) {
                i2cbuf[0] = rating;
                at24c08_write(selected_id * 4 + 3, i2cbuf, 1);
            }
            //i2cbuf[1] = score >> 8;
            //i2cbuf[2] = (unsigned char)score;
            //i2cbuf[3] = rating;
            ui_status = UI_GAME_RESULT;
            lcd_scroll_phase = 0;
            lcd_scroll_phase_counter = 0;
            entering_new_ui = 1;
        }
    }
    if (ui_status == UI_CLEAR_PERFORMING) {
        if (lcd_scroll_phase >> 1) {
            unsigned char i;
            i2cbuf[0] = 0x00;
            for (i = 0; i <= MAX_SONG_ID; i++) {
                at24c08_write(i * 4, i2cbuf, 1);
            }
            ui_status = UI_STARTUP;
            selected_id = 0;
            selected_music_id = 0;
            lcd_scroll_phase = 0;
            lcd_scroll_phase_counter = 0;
            entering_new_ui = 1;
        }
    }
    if (key1_flag == 1) { // Key 1 pressed
        key1_flag = 0;
        switch (ui_status) {
            case UI_TITLE:
                lcd_scroll_phase = 0;
                lcd_scroll_phase_counter = 0;
                ui_status = UI_MODE_SELECT;
                current_music = music_list[MODE_SELECT_BGM_ID];
                music_status = MUSIC_START;
                entering_new_ui = 1;
                break;
            case UI_MODE_SELECT:
                lcd_scroll_phase = 0;
                lcd_scroll_phase_counter = 0;
                ui_status = mode_entry[selected_id].mode_ui_id;
                entering_new_ui = 1;
                selected_mode_id = selected_id;
                selected_id = selected_music_id;
                if (ui_status == UI_CLEAR_CONFIRM) {
                    music_status = MUSIC_END;
                    break;
                }
                current_music = music_list[0];
                music_status = MUSIC_PREVIEW_START;
                break;
            case UI_CLEAR_CONFIRM:
                ui_status = UI_CLEAR_PERFORMING;
                lcd_scroll_phase = 0;
                lcd_scroll_phase_counter = 0;
                entering_new_ui = 1;
                break;
            case UI_GAME_MENU:
            case UI_APPR_MENU:
                current_music = music_list[selected_id];
                current_chart = chart_list[selected_id];
                current_score_std = music_entry[selected_id].score_std;
                lcd_scroll_phase = 0;
                lcd_scroll_phase_counter = 0;
                music_status = MUSIC_START;
                //ui_status = UI_ENTER_PLAYING;
                if (ui_status == UI_GAME_MENU) ui_status = UI_GAME_PLAYING;
                else ui_status = UI_APPR_PLAYING;
                entering_new_ui = 1;
                break;
            case UI_APPR_PLAYING:
            case UI_GAME_PLAYING:
                switch (music_status) {
                    case MUSIC_PLAYING:
                        music_status = MUSIC_PAUSE;
                        break;
                    case MUSIC_PAUSING:
                        gameplay_key1_pressed = 0;
                        gameplay_key2_pressed = 0;
                        music_status = MUSIC_RESUME;
                        break;
                    case MUSIC_ENDING:
                        music_status = MUSIC_START;
                        break;
                }
                break;
            case UI_GAME_NEW_HI:
                ui_status = UI_GAME_SAVING;
                lcd_scroll_phase = 0;
                lcd_scroll_phase_counter = 0;
                entering_new_ui = 1;
                break;
            case UI_GAME_SAVING:
                break;
            case UI_GAME_RESULT:
                ui_status = UI_GAME_PLAYING;
                lcd_scroll_phase = 0;
                lcd_scroll_phase_counter = 0;
                music_status = MUSIC_START;
                entering_new_ui = 1;
                break;
        }
    }
    if (key2_flag == 1) { // Key 2 pressed
        key2_flag = 0;
        switch (ui_status) {
            case UI_MODE_SELECT:
                selected_id--;
                lcd_scroll_phase = 0;
                lcd_scroll_phase_counter = 0;
                if (selected_id == 255) selected_id = MAX_MODE_ID;
                entering_new_ui = 1;
                break;
            case UI_GAME_MENU:
            case UI_APPR_MENU:
                selected_id--;
                lcd_scroll_phase = 0;
                lcd_scroll_phase_counter = 0;
                if (selected_id == 255) selected_id = MAX_SONG_ID;
                current_music = music_list[selected_id];
                music_status = MUSIC_PREVIEW_START;
                entering_new_ui = 1;
                break;
            case UI_GAME_PLAYING:
                gameplay_key1_pressed = 1;
                break;
            case UI_APPR_PLAYING:
                if (music_progress <= 64) {
                    selected_id--;
                    if (selected_id == 255) selected_id = MAX_SONG_ID;
                    current_music = music_list[selected_id];
                }
                lcd_scroll_phase = 0;
                lcd_scroll_phase_counter = 0;
                music_status = MUSIC_START;
                entering_new_ui = 1;
                break;
        }
    }
    if (key3_flag == 1) { // Key 3 pressed
        key3_flag = 0;
        switch (ui_status) {
            case UI_MODE_SELECT:
                selected_id++;
                lcd_scroll_phase = 0;
                lcd_scroll_phase_counter = 0;
                if (selected_id > MAX_MODE_ID) selected_id = 0;
                entering_new_ui = 1;
                break;
            case UI_GAME_MENU:
            case UI_APPR_MENU:
                selected_id++;
                lcd_scroll_phase = 0;
                lcd_scroll_phase_counter = 0;
                if (selected_id > MAX_SONG_ID) selected_id = 0;
                current_music = music_list[selected_id];
                music_status = MUSIC_PREVIEW_START;
                entering_new_ui = 1;
                break;
            case UI_GAME_PLAYING:
                gameplay_key2_pressed = 1;
                break;
            case UI_APPR_PLAYING:
                selected_id++;
                lcd_scroll_phase = 0;
                lcd_scroll_phase_counter = 0;
                if (selected_id > MAX_SONG_ID) selected_id = 0;
                current_music = music_list[selected_id];
                music_status = MUSIC_START;
                entering_new_ui = 1;
                break;
        }
    }
    if (key4_flag == 1) { // Key 4 pressed
        key4_flag = 0;
        switch (ui_status) {
            case UI_MODE_SELECT:
                ui_status = UI_TITLE;
                current_music = music_list[TITLE_BGM_ID];
                music_status = MUSIC_START;
                entering_new_ui = 1;
                break;
            case UI_CLEAR_CONFIRM:
            case UI_GAME_MENU:
            case UI_APPR_MENU:
                ui_status = UI_MODE_SELECT;
                selected_music_id = selected_id;
                selected_id = selected_mode_id;
                current_music = music_list[MODE_SELECT_BGM_ID];
                music_status = MUSIC_START;
                entering_new_ui = 1;
                break;
            case UI_GAME_PLAYING:
            case UI_GAME_RESULT:
                lcd_scroll_phase = 0;
                lcd_scroll_phase_counter = 0;
                ui_status = UI_GAME_MENU;
                current_music = music_list[selected_id];
                music_status = MUSIC_PREVIEW_START;
                entering_new_ui = 1;
                break;
            case UI_APPR_PLAYING:
                lcd_scroll_phase = 0;
                lcd_scroll_phase_counter = 0;
                ui_status = UI_APPR_MENU;
                current_music = music_list[selected_id];
                music_status = MUSIC_PREVIEW_START;
                entering_new_ui = 1;
                break;
        }
    }
    if (ui_status == UI_GAME_MENU) {
        if (entering_new_ui) {
            at24c08_read(selected_id * 4, i2cbuf, 4);
            if (i2cbuf[0] != MAGICNUM) {
                saved_hi_score = 0;
                saved_hi_rating = 0;
            } else {
                saved_hi_score = i2cbuf[1];
                saved_hi_score <<= 8;
                saved_hi_score += i2cbuf[2];
                saved_hi_rating = i2cbuf[3];
            }
        }
    }
}

//void ui_init() {
//    ui_status = UI_ENTER_MENU;
//    entering_new_ui = 1;
//}