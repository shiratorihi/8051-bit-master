#ifndef __UI_H__
#define __UI_H__
#endif

#include <STC89C5xRC.H>

#define UI_ENTER_MENU 0
#define UI_MENU 1
#define UI_ENTER_PLAYING 2
#define UI_PLAYING 3

extern unsigned char ui_status;

void ui_tick();
//void ui_init();