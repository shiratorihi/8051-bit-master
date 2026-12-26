#include "gameplay.h"
#include "music.h"
#include "chart.h"
#include "ui.h"
#include "buzzer2.h"
#include "max7219.h"
#include "w25qxx.h"
#include "data.h"

#define RED_LED P25
#define YELLOW_LED P26
#define GREEN_LED P27

#define GOOD_CRIT 1
#define OK_CRIT 3
#define BAD_CRIT 5

#define COMBO 0
#define SCORE 1

#define NONE 0
#define RED 1
#define YELLOW 2
#define GREEN 3

#define ON 0
#define OFF 1

#define LIGHT_DURATION 16

unsigned int next_play_note, next_play_note_timestamp;
unsigned char current_light, light_countdown;
unsigned char good_count, ok_count, bad_count, miss_count;
unsigned char rating;
int diff;

unsigned int score, scorebuf, combo, max_combo;
unsigned int current_score_std;

bit gameplay_key1_pressed, gameplay_key2_pressed;
bit press_sound_flag;
bit not_pressed;
bit chart_finished;
bit score_update;

void seg_show_num(unsigned int num, bit pos) {
    // pos = 1 for score, pos = 0 for combo
    unsigned char i, digit;
    for (digit = 6 - pos * 5; digit < 9 - pos * 3; digit++) {
        i = num % 10;
        num /= 10;
        max7219_writereg(digit, i);
    }
}

void seg_show_rt(unsigned char rating) {
    switch (rating) {
        case 0:
            max7219_writereg(8, 0x76);
            max7219_writereg(7, 0x4E);
            break;
        case 1:
            max7219_writereg(8, 0x4E);
            max7219_writereg(7, 0x0E);
            break;
        case 2:
            max7219_writereg(8, 0x47);
            max7219_writereg(7, 0x4E);
            break;
        case 3:
            max7219_writereg(8, 0x77);
            max7219_writereg(7, 0x5E);
            break;
    }
    max7219_writereg(6, 0x01);
}

void eliminate_note() {
    unsigned char pos = 63 - JUDGELINE_OFFSET + diff;
    unsigned char col = 7 - pos / 8;
    unsigned char row = pos % 8;
    chart_buffer[col] = chart_buffer[col] & ~(1 << row);
}

void evaluate_press() {
    diff = music_progress - next_play_note_timestamp;
    if (diff >= -BAD_CRIT && diff <= BAD_CRIT) {
        if (diff <= GOOD_CRIT && diff >= -GOOD_CRIT) {
            current_light = GREEN;
            combo++;
            good_count++;
            score_update = 1;
            seg_show_num(combo, COMBO);
            score += current_score_std;
        }
        else if (diff <= OK_CRIT && diff >= -OK_CRIT) {
            current_light = YELLOW;
            combo++;
            ok_count++;
            score_update = 1;
            seg_show_num(combo, COMBO);
            score += (current_score_std >> 1);
        }
        else {
            current_light = RED;
            if (max_combo < combo) max_combo = combo;
            combo = 0;
            bad_count++;
            score_update = 1;
            seg_show_num(combo, COMBO);
            //score += 1;
        }
        light_countdown = LIGHT_DURATION;
        eliminate_note();
        next_play_note++;
        w25qxx_read(current_chart + next_play_note, serbuf, 1);
        
//        if (current_chart[next_play_note] != END_CHART) {
//            next_play_note_timestamp += current_chart[next_play_note];
//        }
        
        if (serbuf[0] != END_CHART) {
            next_play_note_timestamp += serbuf[0];
        }
        else chart_finished = 1;
    }
}

void gameplay_init() {
    selected_max7219 = 1;
    max7219_7seg_init();
    
    //gameplay_key1_pressed = 0;
    //gameplay_key2_pressed = 0;
    //press_sound_flag = 0;
    //chart_finished = 0;
    //current_light = NONE;
}

void gameplay_tick() {
    if (ui_status != UI_GAME_PLAYING) {
        if (entering_new_ui == 1) {
            RED_LED = OFF;
            YELLOW_LED = OFF;
            GREEN_LED = OFF;
        }
    }
    selected_max7219 = 1;
    switch (ui_status) {
        case UI_MODE_SELECT:
            if (entering_new_ui) {
                max7219_writereg(0x09, 0x00);
                max7219_clear();
            }
            break;
        case UI_GAME_MENU:
            if (entering_new_ui) {
                max7219_writereg(0x09, 0x1F); // Decode 5 digits from right
                seg_show_rt(saved_hi_rating);
                seg_show_num(saved_hi_score, 1);
            }
            break;
        case UI_GAME_PLAYING:
        case UI_GAME_RESULT:
        case UI_GAME_NEW_HI:
        case UI_GAME_SAVING:
            if (entering_new_ui) max7219_writereg(0x09, 0xFF); // Decode all 8 digits
            
            switch (music_status) {
                case MUSIC_START:
                    next_play_note = 0;
                
                    w25qxx_read(current_chart + next_play_note, serbuf, 1);
                    //next_play_note_timestamp = current_chart[0];
                    next_play_note_timestamp = serbuf[0];
                    chart_finished = 0;
                    score = 0;
                    scorebuf = 0;
                    combo = 0;
                    max_combo = 0;
                    good_count = 0;
                    ok_count = 0;
                    bad_count = 0;
                    miss_count = 0;
                    gameplay_key1_pressed = 0;
                    gameplay_key2_pressed = 0;
                    press_sound_flag = 0;
                    light_countdown = 0;
                    max7219_clear();
                    entering_new_ui = 1;
                    score_update = 1;
                    break;
                case MUSIC_PAUSE:
                    press_sound_flag = 0;
                    break;
                case MUSIC_PLAYING:
                    if (scorebuf != score) {
                        if (score - scorebuf >= 100) {
                            scorebuf += 50;
                        }
                        if (score - scorebuf >= 10) {
                            scorebuf += 5;
                        }
                        else scorebuf++;
                        seg_show_num(scorebuf, SCORE);
                    }
                    if (chart_finished) {
                        if (max_combo < combo) max_combo = combo;
                        break;
                    }
                    
                    not_pressed = 1;
                    if (gameplay_key1_pressed) {
                        gameplay_key1_pressed = 0;
                        evaluate_press();
                        press_sound_flag = 1;
                        not_pressed = 0;
                    }
                    if (gameplay_key2_pressed) {
                        gameplay_key2_pressed = 0;
                        evaluate_press();
                        press_sound_flag = 1;
                        not_pressed = 0;
                    }
                    if (not_pressed) {
                        diff = music_progress - next_play_note_timestamp;
                        if (diff > BAD_CRIT) {
                            current_light = RED;
                            if (max_combo < combo) max_combo = combo;
                            combo = 0;
                            miss_count++;
                            score_update = 1;
                            seg_show_num(combo, COMBO);
                            light_countdown = LIGHT_DURATION;
                            next_play_note++;
                            w25qxx_read(current_chart + next_play_note, serbuf, 1);
                            
//                            if (current_chart[next_play_note] != END_CHART) {
//                                next_play_note_timestamp += current_chart[next_play_note];
//                            }
                            
                            if (serbuf[0] != END_CHART) {
                                next_play_note_timestamp += serbuf[0];
                            }
                            else chart_finished = 1;
                        }
                    }
                    break;
                case MUSIC_END:
                    press_sound_flag = 0;
                    if (score >= 6000) {
                        if (miss_count == 0 && bad_count == 0) {
                            if (ok_count == 0) rating = 3;
                            else rating = 2;
                        } else rating = 1;
                    } else rating = 0;
                    break;
            break;
        }
    }
    
    if (light_countdown == 0) {
        current_light = NONE;
    }
    switch (current_light) {
        case NONE:
            RED_LED = OFF;
            YELLOW_LED = OFF;
            GREEN_LED = OFF;
            break;
        case RED:
            RED_LED = ON;
            YELLOW_LED = OFF;
            GREEN_LED = OFF;
            light_countdown--;
            break;
        case YELLOW:
            RED_LED = OFF;
            YELLOW_LED = ON;
            GREEN_LED = OFF;
            light_countdown--;
            break;
        case GREEN:
            RED_LED = OFF;
            YELLOW_LED = OFF;
            GREEN_LED = ON;
            light_countdown--;
            break;
    }
}