#include "key.h"

bit key1_status, key2_status, key3_status, key4_status;
bit key1_flag, key2_flag, key3_flag, key4_flag;
bit key_sound_flag;

#define KEY1 P11
#define KEY2 P12
#define KEY3 P13
#define KEY4 P14

//#define KEY_UP 0
//#define KEY_PRESSED 1
//#define KEY_DOWN 2
//#define KEY_LIFTED 3

#define KEY_LIFTED 0
#define KEY_PRESSED 1

void key_tick() {
    if (key1_status == KEY_LIFTED) {
        if (KEY1 == 0) {
            key1_status = KEY_PRESSED;
            key1_flag = 1;
            key_sound_flag = 1;
        }
    } else {
        if (KEY1 == 1) key1_status = KEY_LIFTED;
    }
    
    if (key2_status == KEY_LIFTED) {
        if (KEY2 == 0) {
            key2_status = KEY_PRESSED;
            key2_flag = 1;
            key_sound_flag = 1;
        }
    } else {
        if (KEY2 == 1) key2_status = KEY_LIFTED;
    }
    
    if (key3_status == KEY_LIFTED) {
        if (KEY3 == 0) {
            key3_status = KEY_PRESSED;
            key3_flag = 1;
            key_sound_flag = 1;
        }
    } else {
        if (KEY3 == 1) key3_status = KEY_LIFTED;
    }
    
    if (key4_status == KEY_LIFTED) {
        if (KEY4 == 0) {
            key4_status = KEY_PRESSED;
            key4_flag = 1;
            key_sound_flag = 1;
        }
    } else {
        if (KEY4 == 1) key4_status = KEY_LIFTED;
    }
}

//void key_init() {
//    key1_status = KEY_LIFTED;
//    key1_flag = 0;
//    key2_status = KEY_LIFTED;
//    key2_flag = 0;
//    key3_status = KEY_LIFTED;
//    key3_flag = 0;
//    key4_status = KEY_LIFTED;
//    key4_flag = 0;
//    KEY1 = 1;
//    KEY2 = 1;
//    KEY3 = 1;
//    KEY4 = 1;
//}