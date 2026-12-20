#include "chart.h"
#include "music.h"
#include "max7219.h"

unsigned char chart_buffer[8];
unsigned char chart_tickcount;
unsigned char chart_phase;
unsigned int next_chart_note;
unsigned int next_chart_note_timestamp;

chart_ptr_p current_chart;

void chart_display() {
    unsigned char i;
    for (i = 0; i < 8; i++) {
        max7219_writereg(i + 1, chart_buffer[i]);
    }
}

void array_shift_left(bit fill) {
    unsigned char i;
    bit carry;
    bit high;

    carry = fill;

    for (i = 7; i != 0; i--)
    {
        high = (chart_buffer[i] & 0x80) ? 1 : 0;
        chart_buffer[i] = (unsigned char)((chart_buffer[i] << 1) | carry);
        carry = high;
    }
    chart_buffer[0] = (unsigned char)((chart_buffer[0] << 1) | carry);
}

void chart_init() {
    //selected_max7219 = 0;
    max7219_chart_init();
    
    //chart_tickcount = 0;
    //chart_phase = 0;
}

void chart_tick() {
    selected_max7219 = 0;
    switch (music_status) {
        case MUSIC_PLAYING:
            if (music_progress + 64 - 4 == next_chart_note_timestamp) {
                array_shift_left(1);
                next_chart_note++;
                next_chart_note_timestamp = current_chart[next_chart_note];
            }
            else {
                array_shift_left(0);
            }
            chart_display();
            break;
        case MUSIC_START:
            next_chart_note = 0;
            next_chart_note_timestamp = current_chart[next_chart_note];
            //max7219_clear();
            break;
        case MUSIC_END:
            max7219_clear();
    }
}