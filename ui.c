#include "ui.h"
#include "lcd.h"
#include "key.h"
#include "music.h"
#include "buzzer2.h"
#include "chart.h"
#include "data.h"
#include "gameplay.h"

unsigned char ui_status;
unsigned char selected_id, selected_mode_id, selected_music_id;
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
        ui_status = UI_GAME_RESULT;
        entering_new_ui = 1;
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
                selected_mode_id = selected_id;
                selected_id = selected_music_id;
                current_music = music_list[0];
                music_status = MUSIC_PREVIEW_START;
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
}

//void ui_init() {
//    ui_status = UI_ENTER_MENU;
//    entering_new_ui = 1;
//}