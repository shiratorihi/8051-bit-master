#include "chart.h"
#include "music.h"
#include "ui.h"
#include "max7219.h"
#include "w25qxx.h"
#include "data.h"

unsigned char chart_buffer[8];
unsigned int next_chart_note;
unsigned int next_chart_note_timestamp;

chart_ptr_p current_chart;

void buffer_clear() {
    unsigned char i;
    for (i = 0; i < 8; i++) {
        chart_buffer[i] = 0;
    }
}

void chart_shift_left(bit fill) {
    unsigned char i;
    bit carry;
    bit high;

    carry = fill;

    for (i = 7; i != 0; i--)
    {
        high = (chart_buffer[i] & 0x80) ? 1 : 0;
        chart_buffer[i] = (chart_buffer[i] << 1) | carry;
        max7219_writereg(i + 1, chart_buffer[i]);
        carry = high;
    }
    chart_buffer[0] = (chart_buffer[0] << 1) | carry;
    max7219_writereg(1, chart_buffer[0]);
}

void chart_init() {
    //selected_max7219 = 0;
    max7219_chart_init();
    
    //chart_tickcount = 0;
    //chart_phase = 0;
}

void chart_tick() {
    selected_max7219 = 0;
    if (ui_status != UI_GAME_PLAYING) {
        if (entering_new_ui) max7219_clear();
        return;
    }
    switch (music_status) {
        case MUSIC_PLAYING:
            if (music_progress + 64 - JUDGELINE_OFFSET == next_chart_note_timestamp) {
                chart_shift_left(1);
                next_chart_note++;
                
                w25qxx_read(current_chart + next_chart_note, serbuf, 1);
                //next_chart_note_timestamp += current_chart[next_chart_note];
                next_chart_note_timestamp += serbuf[0];
            }
            else {
                chart_shift_left(0);
            }
            //chart_display();
            break;
        case MUSIC_START:
            next_chart_note = 0;
            
            w25qxx_read(current_chart + next_chart_note, serbuf, 1);
            //next_chart_note_timestamp = current_chart[next_chart_note];
            next_chart_note_timestamp = serbuf[0];
            //max7219_clear();
            buffer_clear();
            break;
        case MUSIC_END:
            max7219_clear();
    }
}