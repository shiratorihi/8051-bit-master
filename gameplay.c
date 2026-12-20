#include "gameplay.h"
#include "music.h"
#include "chart.h"
#include "buzzer2.h"
#include "max7219.h"

#define RED_LED P25
#define YELLOW_LED P26
#define GREEN_LED P27

#define NONE 0
#define RED 1
#define YELLOW 2
#define GREEN 3

#define ON 0
#define OFF 1

#define LIGHT_DURATION 16

unsigned int next_play_note, next_play_note_timestamp;
unsigned char current_light, light_countdown;
int diff;
bit gameplay_key1_pressed, gameplay_key2_pressed;
bit press_sound_flag;
bit not_pressed;
bit chart_finished;

void seg_display(unsigned int dat) {
    unsigned char i, digit;
    digit = 8;
    while (digit) {
        i = dat % 10;
        dat /= 10;
        max7219_writereg(9 - digit, i & 0x0F);
        digit--;
    }
}

void evaluate_press() {
    diff = music_progress - next_play_note_timestamp;
    if (diff <= 1 && diff >= -1) {
        current_light = GREEN;
        light_countdown = LIGHT_DURATION;
        next_play_note++;
        if (current_chart[next_play_note] != 65535) {
            next_play_note_timestamp = current_chart[next_play_note];
        }
        else chart_finished = 1;
    }
    else if (diff <= 3 && diff >= -3) {
        current_light = YELLOW;
        light_countdown = LIGHT_DURATION;
        next_play_note++;
        if (current_chart[next_play_note] != 65535) {
            next_play_note_timestamp = current_chart[next_play_note];
        }
        else chart_finished = 1;
    }
    else if ((diff <= -4 && diff >= -5) || (diff <= 5 && diff >= 4)) {
        current_light = RED;
        light_countdown = LIGHT_DURATION;
        next_play_note++;
        if (current_chart[next_play_note] != 65535) {
            next_play_note_timestamp = current_chart[next_play_note];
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
    selected_max7219 = 1;
    seg_display(music_progress);
    switch (music_status) {
        case MUSIC_START:
            next_play_note = 0;
            next_play_note_timestamp = current_chart[0];
            chart_finished = 0;
            break;
        case MUSIC_PLAYING:
            if (chart_finished) {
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
                if (diff >= 6) {
                    current_light = RED;
                    light_countdown = LIGHT_DURATION;
                    next_play_note++;
                    if (current_chart[next_play_note] != 65535) {
                        next_play_note_timestamp = current_chart[next_play_note];
                    }
                    else chart_finished = 1;
                }
            }
            break;
        case MUSIC_END:
            press_sound_flag = 0;
            break;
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
    if (light_countdown == 0) {
        current_light = NONE;
    }
}