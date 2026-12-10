#ifndef __UI_H__
#define __UI_H__
#endif

#include <STC89C5xRC.H>

#define UI_MENU 0
#define UI_PLAYING 1

extern unsigned char ui_status;

extern void ui_tick();
extern void ui_init();