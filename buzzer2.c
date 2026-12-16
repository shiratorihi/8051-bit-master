#include "buzzer2.h"
#include "music.h"
#include "gameplay.h"
#include "key.h"

unsigned int t2_reload_value;
unsigned char current_sound2;
unsigned char press_sound_countdown;

void sound_buzz2(unsigned char sound_index) {
    t2_reload_value = sound_table[sound_index];
    TH2 = t2_reload_value >> 8;
    TL2 = t2_reload_value; // Intended for articulation between same sounds
    TR2 = 1;
}

void sound_stop2() {
    TR2 = 0;
    BUZZER2 = 0; // Eliminates DC bias
}

void buzzer2_init() {
    current_sound2 = NULL_SOUND;
    sound_stop2();
}

void buzzer2_tick() {
    if (press_sound_flag) {
        press_sound_flag = 0;
        key_sound_flag = 0;
        press_sound_countdown = 4;
        sound_buzz2(C5);
    }
    else if (key_sound_flag) {
        key_sound_flag = 0;
        press_sound_countdown = 4;
        sound_buzz2(C4);
    }
    if (press_sound_countdown) {
        press_sound_countdown--;
    }
    else sound_stop2();
}