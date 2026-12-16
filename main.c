#include <STC89C5xRC.H>
#include "lcd.h"
#include "key.h"
#include "music.h"
#include "data.h"
#include "ui.h"
#include "chart.h"
#include "buzzer2.h"
#include "gameplay.h"

bit master_tickflag;

void timer_init() {
    // Timer 0 used as buzzer sound generator
    // Timer 1 used as BPM/systick generator
    // Timer 2 used as aux buzzer sound generator
    TMOD = 0x11;
    ET0 = 1;
    ET1 = 1;
    ET2 = 1;
    PT0 = 1;
    PT0 = 1; // Timer 0 has highest priority
    PT2 = 1; // Timer 2 has sub-highest priority
    T2CON = 0x05;
    TR1 = 1;
    EA = 1;
}

void main() {
    timer_init();
    ui_init();
    music_init();
    buzzer2_init();
    key_init();
    lcd_init();
    chart_init();
    gameplay_init();
    master_tickflag = 0;
    while (1) {
        while (!master_tickflag);
        master_tickflag = 0;
        
        key_tick_simplified();
        ui_tick();
        chart_tick_simplified();
        gameplay_tick();
        music_tick();
        buzzer2_tick();
        lcd_tick();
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
}

void timer2_isr() interrupt 5 {
    TH2 = (unsigned char)(t2_reload_value >> 8);
    TL2 = (unsigned char)(t2_reload_value);
    TF2 = 0;
    BUZZER2 = !BUZZER2;
}