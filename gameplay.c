#include "gameplay.h"
#include "music.h"
#include "chart.h"
#include "ui.h"
#include "buzzer2.h"
#include "max7219.h"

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
    for (digit = 1 + pos * 3; digit < 4 + pos * 5; digit++) {
        i = num % 10;
        num /= 10;
        max7219_writereg(digit, i);
    }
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
        
        if (current_chart[next_play_note] != END_CHART) {
            next_play_note_timestamp += current_chart[next_play_note];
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
            selected_max7219 = 1;
            max7219_clear();
            RED_LED = OFF;
            YELLOW_LED = OFF;
            GREEN_LED = OFF;
        }
        return;
    }
    
    selected_max7219 = 1;
    switch (music_status) {
        case MUSIC_START:
            next_play_note = 0;
            next_play_note_timestamp = current_chart[0];
            chart_finished = 0;
            score = 0;
            scorebuf = 0;
            combo = 0;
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
                    if (current_chart[next_play_note] != END_CHART) {
                        next_play_note_timestamp += current_chart[next_play_note];
                    }
                    else chart_finished = 1;
                }
            }
            break;
        case MUSIC_END:
            press_sound_flag = 0;
            break;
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