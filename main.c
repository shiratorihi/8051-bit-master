#include <STC89C5xRC.H>
#include "lcd.h"
#include "key.h"
#include "music.h"
#include "data.h"
#include "ui.h"
#include "chart.h"
#include "buzzer2.h"
#include "gameplay.h"
#include "max7219.h"

bit master_tickflag;

void timer_init() {
    // Timer 0 used as buzzer sound generator
    // Timer 1 used as BPM/systick generator
    // Timer 2 used as aux buzzer sound generator
    // Timer 0 has highest priority
    // Timer 2 has sub-highest priority
//    TMOD = 0x11;
//    ET0 = 1;
//    ET1 = 1;
//    ET2 = 1;
//    PT0 = 1;
//    PT0 = 1; // Timer 0 has highest priority
//    PT2 = 1; // Timer 2 has sub-highest priority
//    T2CON = 0x05;
//    TR1 = 1;
//    EA = 1;
    
    TMOD = 0x11; // T0/T1 Mode 1(16-bit)
    TCON = 0x40; // TR1=1
    T2CON = 0x01; // TR2=1, CP=1
    IPH = 0x02; // PT0H=1
    IP = 0x22; // PT0=1, PT2=1
    IE = 0xAA; // EA=1, ET2=1, ET1=1, ET0=1
}

void main() {
    timer_init();
    //ui_init();
    music_init();
    buzzer2_init();
    //key_init();
    lcd_init();
    chart_init();
    gameplay_init();
    master_tickflag = 0;
    while (1) {
        while (!master_tickflag);
        master_tickflag = 0;
        
        //P04 = 1;
        key_tick();
        //P04 = 0;
        //P05 = 1;
        ui_tick();
        //P05 = 0;
        //P06 = 1;
        gameplay_tick();
        //P06 = 0;
        //P07 = 1;
        
        chart_tick();
        //P07 = 0;
        //P23 = 1;
        lcd_tick();
        //P23 = 0;
        //P24 = 1;
        music_tick();
        //P24 = 0;
        //P10 = 1;
        buzzer2_tick();
        //P10 = 0;
        
        //P03 = 0;
    }
}

void timer0_isr() interrupt 1 {
    TH0 = (unsigned char)(t0_reload_value >> 8);
    TL0 = (unsigned char)(t0_reload_value);
    BUZZER = !BUZZER;
}

void timer1_isr() interrupt 3 {
    TH1 = (unsigned char)(t1_reload_value >> 8);
    TL1 = (unsigned char)(t1_reload_value);

    master_tickflag = 1;
    //P03 = 1;
}

void timer2_isr() interrupt 5 {
    TH2 = (unsigned char)(t2_reload_value >> 8);
    TL2 = (unsigned char)(t2_reload_value);
    TF2 = 0;
    BUZZER2 = !BUZZER2;
}