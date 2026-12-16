#ifndef __MUSIC_H__
#define __MUSIC_H__
#endif

#include <STC89C5xRC.H>

#define BUZZER2 P20

extern unsigned int t2_reload_value;

void buzzer2_init();
void buzzer2_tick();