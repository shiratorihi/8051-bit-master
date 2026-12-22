#ifndef __BUZZER2_H__
#define __BUZZER2_H__

#include <STC89C5xRC.H>

#define BUZZER2 P20

extern unsigned int t2_reload_value;

void buzzer2_init();
void buzzer2_tick();

#endif