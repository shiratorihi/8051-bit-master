#include "chart.h"
#include "music.h"

#define SER P22
#define RCK P23
#define SCK P24

#define CHARTLEN 32

//unsigned char chart_buffer[CHARTLEN];
unsigned char chart_tickcount;
unsigned char chart_phase;
unsigned int next_chart_note;
unsigned int next_chart_note_timestamp;
//bit double_speed_enabled;

//extern code chart_ptr_p chart_list[];
chart_ptr_p current_chart;

void hc595_clear() {
    unsigned char i;
    for (i = 0; i < CHARTLEN; i++) {
        SER = OFF;
        SCK = 1;
        SCK = 0;
    }
    RCK = 1;
    RCK = 0;
}

void hc595_init() {
    SCK = 0;
    RCK = 0;
    SER = 0;
    hc595_clear();
}

//void hc595_send(unsigned char *send_data, unsigned char len) {
//    unsigned char current_byte, i;
//    while (len) {
//        len--;
//        current_byte = *send_data;
//        for (i = 8; i; i--) {
//            SER = (current_byte & 0x80) ? 1 : 0;  // MSB first
//            current_byte <<= 1;
//            SCK = 1;
//            SCK = 0;
//        }
//        send_data++;
//    }
//    RCK = 1; // Trigger latch
//    RCK = 0;
//}

//void bitstream_shift_left_1(unsigned char *buf, unsigned char len) {
//    unsigned char i, j;
//    unsigned char carry = 0;

//    for (i = len; i > 0; i--) {
//        j = buf[i - 1];
//        buf[i - 1] = (j << 1) | carry;
//        carry = j >> 7;
//    }
//}

void chart_init() {
    hc595_init();
    chart_tickcount = 0;
    chart_phase = 0;
    //double_speed_enabled = 0;
}

//void chart_tick() {
//    chart_tickcount++;
//    if (chart_tickcount >= 2){
//        chart_tickcount = 0;
//        chart_phase++;
//        hc595_send(chart_buffer, CHARTLEN);
//        bitstream_shift_left_1(chart_buffer, CHARTLEN);
//        if (chart_phase >= 32) {
//            chart_phase = 0;
//        }
//        else chart_buffer[CHARTLEN - 1] |= 0x01;
//    }
//}

void hc595_shift_1(bit bit_to_shift) {
    SER = bit_to_shift;
    SCK = 1;
    SCK = 0;
}

void hc595_latch() {
    RCK = 1;
    RCK = 0;
}

void chart_tick_simplified() {
    switch (music_status) {
        case MUSIC_PLAYING:
            if (music_progress + CHARTLEN - 4 == next_chart_note_timestamp) {
                hc595_shift_1(ON);
                hc595_latch();
                next_chart_note++;
                next_chart_note_timestamp = current_chart[next_chart_note];
            }
            else {
                hc595_shift_1(OFF);
                hc595_latch();
            }
            break;
        case MUSIC_START:
            next_chart_note = 0;
            next_chart_note_timestamp = current_chart[next_chart_note];
            break;
        case MUSIC_END:
            hc595_clear();
    }
}