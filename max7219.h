#ifndef __MAX7219_H__
#define __MAX7219_H__

#include <STC89C5xRC.H>

extern bit selected_max7219;

void max7219_7seg_init();
void max7219_chart_init();
void max7219_writereg(unsigned char addr, unsigned char dat);
void max7219_clear();

//void max7219_7seg_display(unsigned int dat);
//void max7219_chart_display(unsigned char data *dat);

#endif