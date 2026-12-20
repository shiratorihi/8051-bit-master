#include "max7219.h"

#define DIN P00
#define CLK P02

#define CS1 P01
#define CS2 P22

bit selected_max7219;

void max7219_sendbyte(unsigned char dat) {
    unsigned char i;
    for (i = 0; i < 8; i++)
    {
        CLK = 0;
        DIN = (dat & 0x80) ? 1 : 0;
        CLK = 1;
        dat <<= 1;
    }
}

void max7219_writereg(unsigned char addr, unsigned char dat) {
    CS1 = selected_max7219;
    CS2 = !selected_max7219;
    
    max7219_sendbyte(addr);
    max7219_sendbyte(dat);

    CS1 = 1;
    CS2 = 1;
}

void max7219_7seg_init() {
    max7219_writereg(0x0C, 0x01); // Shutdown mode off
    max7219_writereg(0x0B, 0x07); // Scan all 8 digits
    max7219_writereg(0x09, 0xFF); // Decode all 8 digits
    //max7219_writereg(0x0A, 0x00); // Intensity
    //max7219_writereg(0x0F, 0x00); // Display test off
    max7219_clear();
}

void max7219_chart_init() {
    max7219_writereg(0x0C, 0x01); // Shutdown mode off
    max7219_writereg(0x0B, 0x07); // Scan all 8 digits
    //max7219_writereg(0x09, 0x00); // Decode no digits
    //max7219_writereg(0x0A, 0x00); // Intensity
    //max7219_writereg(0x0F, 0x00); // Display test off
    max7219_clear();
}

void max7219_clear() {
    unsigned char i;
    for (i = 1; i < 9; i++) {
        max7219_writereg(i, 0x00);
    }
}