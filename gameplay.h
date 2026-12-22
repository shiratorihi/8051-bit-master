#ifndef __GAMEPLAY_H__
#define __GAMEPLAY_H__

#include <STC89C5xRC.H>

extern bit gameplay_key1_pressed, gameplay_key2_pressed, press_sound_flag;

void gameplay_init();
void gameplay_tick();

#endif