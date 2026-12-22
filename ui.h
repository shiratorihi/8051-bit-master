#ifndef __UI_H__
#define __UI_H__

#include <STC89C5xRC.H>

#define UI_STARTUP 0

#define UI_TITLE 1
#define UI_MODE_SELECT 2

#define UI_GAME_MENU 3
#define UI_GAME_PLAYING 4
#define UI_GAME_RESULT 5

#define UI_APPR_MENU 6
#define UI_APPR_PLAYING 7

extern unsigned char ui_status;
extern unsigned char selected_id;
extern bit entering_new_ui;

void ui_tick();
//void ui_init();

#endif