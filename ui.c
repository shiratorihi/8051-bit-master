#include "ui.h"
#include "lcd.h"
#include "key.h"
#include "music.h"
#include "data.h"

unsigned char ui_status;

void ui_tick() {
    
    P02 = 1;
    if (key_flag[0] == 1) { // Key 1 pressed
        key_flag[0] = 0;
        switch (ui_status) {
            case UI_MENU:
                current_music = music_list[selected_music_id];
                lcd_scroll_phase = 0;
                lcd_scroll_phase_counter = 0;
                music_status = MUSIC_START;
                ui_status = UI_ENTER_PLAYING;
                break;
            case UI_PLAYING:
                switch (music_status) {
                    case MUSIC_PLAYING:
                        music_status = MUSIC_PAUSE;
                        break;
                    case MUSIC_PAUSING:
                        music_status = MUSIC_RESUME;
                        break;
                    case MUSIC_ENDING:
                        music_status = MUSIC_START;
                        break;
                }
        }
    }
    if (key_flag[1] == 1) { // Key 2 pressed
        key_flag[1] = 0;
        switch (ui_status) {
            case UI_MENU:
                selected_music_id--;
                lcd_scroll_phase = 0;
                lcd_scroll_phase_counter = 0;
                if (selected_music_id == 255) selected_music_id = MAX_SONG_ID;
                break;
            case UI_PLAYING:
                break;
        }
    }
    if (key_flag[2] == 1) { // Key 3 pressed
        key_flag[2] = 0;
        switch (ui_status) {
            case UI_MENU:
                selected_music_id++;
                lcd_scroll_phase = 0;
                lcd_scroll_phase_counter = 0;
                if (selected_music_id > MAX_SONG_ID) selected_music_id = 0;
                break;
            case UI_PLAYING:
                break;
        }
    }
    if (key_flag[3] == 1) { // Key 4 pressed
        key_flag[3] = 0;
        switch (ui_status) {
            case UI_MENU:
                break;
            case UI_PLAYING:
                lcd_scroll_phase = 0;
                lcd_scroll_phase_counter = 0;
                music_status = MUSIC_END;
                ui_status = UI_ENTER_MENU;
                set_bpm(BPM_180);
                break;
        }
    }
    P02 = 0;
}

void ui_init() {
    ui_status = UI_ENTER_MENU;
}