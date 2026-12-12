#ifndef __KEY_H__
#define __KEY_H__
#endif

#include <STC89C5xRC.H>

extern unsigned char key_flag[4];

// void key_tick();
void key_tick_simplified();
void key_init();