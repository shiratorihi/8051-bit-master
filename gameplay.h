#ifndef __GAMEPLAY_H__
#define __GAMEPLAY_H__

#include <STC89C5xRC.H>

extern bit gameplay_key1_pressed, gameplay_key2_pressed, press_sound_flag, score_update;
extern unsigned char good_count, ok_count, bad_count, miss_count;
extern unsigned int current_score_std, score, max_combo;
extern unsigned char rating;

void gameplay_init();
void gameplay_tick();

#endif