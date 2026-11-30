#include <STC89C5xRC.H>

#define BUZZER P25
#define _11_0592MHZ

#ifdef _11_0592MHZ
#define C3 64489
#endif

#ifdef _12MHZ

#endif

unsigned int t0_reload_value;

void timer0_init() {
    // Used as buzzer sound generator
    TMOD = 0x01;
    ET0 = 1;
    EA = 1;
    TR0 = 1;
}

void delay() {
    unsigned char i, j;
    i = 255;
    while (i > 0) {
        j = 255;
        while (j > 0) {
            j--;
        }
        i--;
    }
}

void main() {
    t0_reload_value = C3;
    timer0_init();
    while (1) {
//        delay();
//        TR0 = 0;
//        BUZZER = 0;
//        delay();
//        TR0 = 1;
    }
}

void timer0_isr() interrupt 1 {
    BUZZER = !BUZZER;
    TH0 = (unsigned char)(t0_reload_value >> 8);
    TL0 = (unsigned char)(t0_reload_value);
}