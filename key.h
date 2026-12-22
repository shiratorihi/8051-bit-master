#ifndef __KEY_H__
#define __KEY_H__

#include <STC89C5xRC.H>

extern bit key1_status, key2_status, key3_status, key4_status;
extern bit key1_flag, key2_flag, key3_flag, key4_flag;
extern bit key_sound_flag;

void key_tick();
//void key_init();

#endif