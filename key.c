#include "key.h"

unsigned char key[4];
unsigned char key_status[4];
//unsigned char key_tickcount[4];
unsigned char key_flag[4];
bit key_tickflag;

#define KEY1 P11
#define KEY1ID 0
#define KEY2 P12
#define KEY2ID 1
#define KEY3 P13
#define KEY3ID 2
#define KEY4 P14
#define KEY4ID 3

#define KEY_UP 0
#define KEY_PRESSED 1
#define KEY_DOWN 2
#define KEY_LIFTED 3

//void key_tick() {
//    unsigned char i;
//    if (key_tickflag == 1) {
//        key_tickflag = 0;
//        key[KEY1ID] = KEY1;
//        key[KEY2ID] = KEY2;
//        key[KEY3ID] = KEY3;
//        key[KEY4ID] = KEY4;
//        for (i = 0; i < 4; i++) {
//            switch (key_status[i]) {
//                case KEY_UP:
//                    if (key[i] == 0) key_tickcount[i]++;
//                    else key_tickcount[i] = 0;
//                    if (key_tickcount[i] >= 2) {
//                        key_tickcount[i] = 0;
//                        key_status[i] = KEY_PRESSED;
//                    }
//                    break;
//                case KEY_PRESSED:
//                    key_status[i] = KEY_DOWN;
//                    key_flag[i] = 1;
//                    break;
//                case KEY_DOWN:
//                    if (key[i] == 1) key_tickcount[i]++;
//                    else key_tickcount[i] = 0;
//                    if (key_tickcount[i] >= 2) {
//                        key_tickcount[i] = 0;
//                        key_status[i] = KEY_LIFTED;
//                    }
//                    break;
//                case KEY_LIFTED:
//                    key_status[i] = KEY_UP;
//                    break;
//            }
//        }
//    }
//}

void key_tick_simplified() {
    unsigned char i;
    if (key_tickflag == 1) {
        key_tickflag = 0;
        key[KEY1ID] = KEY1;
        key[KEY2ID] = KEY2;
        key[KEY3ID] = KEY3;
        key[KEY4ID] = KEY4;
        for (i = 0; i < 4; i++) {
            switch (key_status[i]) {
                case KEY_UP:
                    if (key[i] == 0) key_status[i] = KEY_PRESSED;
                    break;
                case KEY_PRESSED:
                    key_status[i] = KEY_DOWN;
                    key_flag[i] = 1;
                    break;
                case KEY_DOWN:
                    if (key[i] == 1) key_status[i] = KEY_LIFTED;
                    break;
                case KEY_LIFTED:
                    key_status[i] = KEY_UP;
                    break;
            }
        }
    }
}

void key_init() {
    unsigned char i;
    for (i = 0; i < 4; i++) {
        key_status[i] = KEY_UP;
        //key_tickcount[i] = 0;
        key_flag[i] = 0;
    }
    key_tickflag = 0;
    KEY1 = 1;
    KEY2 = 1;
    KEY3 = 1;
    KEY4 = 1;
}