#include <STC89C5xRC.H>

#define BUZZER P20
#define BUZZER2 P21

#define LCD_IO P3
#define LCD_BUSYFLAG P37

#define LCD_RS P15
#define LCD_RW P16
#define LCD_EN P17

/*
   EN high duration should be at least 450 ns according to datasheet.
   When clock freq == 12 MHz with 12T mode, one machine cycle is 1us,
   so no extra nops required.
*/

bit lcd_check_busy() {
    bit busy_flag;
    LCD_IO = 0xFF; // Prepare to read from io
    LCD_RS = 0;
    LCD_RW = 1;
    LCD_EN = 1;
    busy_flag = LCD_BUSYFLAG;
    LCD_EN = 0;
    return busy_flag;
}

void lcd_write_command(unsigned char lcd_command) {
    while (lcd_check_busy());
    LCD_RS = 0;
    LCD_RW = 0;
    LCD_IO = lcd_command;
    LCD_EN = 1;
    LCD_EN = 0;
}

void lcd_write_data(unsigned char lcd_data) {
    while (lcd_check_busy());
    LCD_RS = 1;
    LCD_RW = 0;
    LCD_IO = lcd_data;
    LCD_EN = 1;
    LCD_EN = 0;
}

unsigned char lcd_buffer[32];
unsigned char strbuf[12];

void lcd_init() {
    unsigned char i;
    LCD_RS = 0;
    LCD_RW = 0;
    LCD_EN = 0;
    lcd_write_command(0x38); // 8-bit mode, 2 lines, 5x8 font
    lcd_write_command(0x0C); // Display on, cursor off, blink off
    lcd_write_command(0x06); // Cursor increment mode, display shift off
    lcd_write_command(0x01); // Clear screen
    
    for (i = 0; i < 32; i++) lcd_buffer[i] = ' ';
}

void display_add_element(unsigned char *str, unsigned char pos, bit align) {
    unsigned char i;
    unsigned char len = 0;
    while (str[len] != '\0') len++;
    if (len > 12) len = 12;
    
    if (align == 0) {
        for (i = 0; i < len; i++) {
            if (str[i]) lcd_buffer[pos + i] = str[i];
        }
    }
    else {
        for (i = 0; i < len; i++) {
            if (str[i]) lcd_buffer[pos - len + 1 + i] = str[i];
        }
    }
}

void display_update() {
    unsigned char i;
    lcd_write_command(0x80); // Change cursor to start of line 1
    for (i = 0; i < 16; i++) lcd_write_data(lcd_buffer[i]);
    lcd_write_command(0xC0); // Change cursor to start of line 2
    for (i = 16; i < 32; i++) lcd_write_data(lcd_buffer[i]);
}

unsigned char uitos(unsigned int num, unsigned char *str) {
    unsigned char tmp[6];
    unsigned char i = 0, j = 0;
    if (num == 0) {
        str[0] = '0';
        str[1] = '\0';
        return 1;
    }
    while (num) {
        tmp[i++] = '0' + (num % 10);
        num /= 10;
    }
    while (i) str[j++] = tmp[--i];
    str[j] = '\0';
    return j;
}

void uctoast(unsigned char num, unsigned char *str) {
    unsigned char i = 0;
    while (num) {
        str[i] = '*';
        i++;
        num--;
    }
    str[i] = '\0';
}

//#define _11_0592MHZ
#define _12_MHZ

#define C4 0
#define Db4 1
#define D4 2
#define Eb4 3
#define E4 4
#define F4 5
#define Gb4 6
#define G4 7
#define Ab4 8
#define A4 9
#define Bb4 10
#define B4 11
#define C5 12
#define Db5 13
#define D5 14
#define Eb5 15
#define E5 16
#define F5 17
#define Gb5 18
#define G5 19
#define Ab5 20
#define A5 21
#define Bb5 22
#define B5 23
#define C6 24
#define Db6 25
#define D6 26
#define Eb6 27
#define E6 28
#define F6 29
#define Gb6 30
#define G6 31
#define Ab6 32
#define A6 33
#define Bb6 34
#define B6 35
#define C7 36

#define BPM_CHANGE_90 251
#define BPM_CHANGE_180 252
#define BPM_CHANGE_360 253
#define NULL_SOUND 254
#define END_SOUND 255

#define BPM_90 0
#define BPM_180 1
#define BPM_360 2

#ifdef _11_0592MHZ
code unsigned int sound_table[] = {
    62022, 62220, 62407, 62583, 62749, 62906, 63054, 63194, 63326, 63450, 63568, 63679, // C4 to B4
    63784, 63883, 63976, 64064, 64147, 64226, 64300, 64369, 64435, 64498, 64556, 64612, // C5 to B5
    64664, 64714, 64760, 64804, 64846, 64885, 64922, 64957, 64990, 65021, 65051, 65078, // C6 to B6
    65105 // C7
};

code unsigned int bpm_table[] = {
    // Overflow rate equ. 64th note with 4/4 time
    27145, // BPM 90
    46345, // BPM 180
    55945  // BPM 360
};
#endif

#ifdef _12_MHZ
code unsigned int sound_table[] = {
    61722, 61937, 62140, 62331, 62511, 62681, 62842, 62994, 63137, 63272, 63400, 63520, // C4 to B4
    63634, 63741, 63842, 63938, 64028, 64113, 64194, 64269, 64341, 64409, 64472, 64533, // C5 to B5
    64589, 64643, 64694, 64741, 64787, 64829, 64869, 64907, 64943, 64977, 65009, 65039, // C6 to B6
    65067 // C7
};

code unsigned int bpm_table[] = {
    // Overflow rate equ. 64th note with 4/4 time
    23878, // BPM 90
    44712, // BPM 180
    55128  // BPM 360
};
#endif

typedef struct {
    unsigned char sound;
    unsigned int timestamp;
} music_data_t;

code music_data_t angel_dream_intro[] = {
    {BPM_CHANGE_90, 0},
    {C5, 0}, {NULL_SOUND, 1}, {C5, 16}, {NULL_SOUND, 17}, {C5, 32}, {NULL_SOUND, 33}, {C5, 48}, {NULL_SOUND, 49},
    {G4, 128}, {C5, 144}, {B4, 176}, {C5, 184}, {D5, 200}, {C5, 216}, {C5, 224}, // Hareno hino sora
    {G4, 256}, {A4, 272}, {A4, 304}, {B4, 312}, {C5, 320}, {E5, 328}, {D5, 344}, {D5, 352}, // Kimochiwo utsushite
    {END_SOUND, 384}
};

code music_data_t angel_dream_climax[] = {
    {BPM_CHANGE_180, 0},
    {C5, 0}, {NULL_SOUND, 1}, {C5, 16}, {NULL_SOUND, 17}, {C5, 32}, {NULL_SOUND, 33}, {C5, 48}, {NULL_SOUND, 49},
    {A5, 128}, {A5, 144}, {Ab5, 160}, {A5, 176}, {B5, 184}, {A5, 200}, {Db6, 208}, {A5, 224}, {NULL_SOUND, 240}, // Teto tewo tsunaide
    {A5, 256}, {A5, 272}, {Ab5, 288}, {A5, 304}, {B5, 312}, {A5, 328}, {Db6, 336}, {A5, 352}, {NULL_SOUND, 368}, // Miraie tobidasou
    {A5, 384}, {A5, 400}, {Ab5, 416}, {A5, 432}, {B5, 440}, {A5, 456}, {Db6, 464}, {A5, 480}, {Gb5, 496}, {A5, 504}, // Onnaji yumeno iro
    {B5, 512}, {A5, 528}, {Db6, 536}, {B5, 552}, {A5, 560}, {A5, 568}, {NULL_SOUND, 624}, // Tadoritsukerukara
    {A5, 640}, {A5, 656}, {Ab5, 672}, {A5, 688}, {B5, 696}, {A5, 712}, {Db6, 720}, {A5, 736}, {NULL_SOUND, 752}, // Meto mewo awasete
    {A5, 768}, {A5, 784}, {Ab5, 800}, {A5, 816}, {B5, 824}, {A5, 840}, {Db6, 848}, {A5, 864}, {NULL_SOUND, 880}, // Yuukiwo wakeaou
    {A5, 896}, {A5, 912}, {Ab5, 928}, {A5, 944}, {B5, 952}, {A5, 968}, {Db6, 976}, {A5, 992}, {Gb5, 1008}, {A5, 1016}, // Kodouno rizumude
    {B5, 1024}, {A5, 1040}, {Db6, 1048}, {B5, 1064}, {A5, 1072}, {A5, 1080}, {NULL_SOUND, 1136}, // Rarara utaimashou
    {END_SOUND, 1152}
};

typedef music_data_t *music_ptr_p;
music_ptr_p music_list[] = {
    angel_dream_intro,
    angel_dream_climax
};
#define ANGEL_DREAM_INTRO 0
#define ANGEL_DREAM_CLIMAX 1
#define MAX_SONG_ID 1

typedef struct {
    unsigned char *music_name;
    unsigned char music_bpm;
    unsigned char difficulty;
    unsigned int music_len;
} music_entry_t;

code music_entry_t music_entry[] = {
    {"Angel Dream Intro", 90, 4, 384},
    {"Angel Dream Climax", 180, 6, 1152}
};

unsigned char selected_music_id;

music_ptr_p current_music;

unsigned int t0_reload_value;
unsigned int t1_reload_value;
unsigned char current_sound;
unsigned int music_progress, next_note, next_note_timestamp;

unsigned char music_status;
bit music_tickflag; //, music2_tickflag;
#define MUSIC_END 0
#define MUSIC_PAUSE 1
#define MUSIC_PAUSING 2
#define MUSIC_RESUME 3
#define MUSIC_PLAYING 4
#define MUSIC_START 5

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

unsigned char ui_status;
#define UI_MENU 0
#define UI_PLAYING 1

void timer_init() {
    // Timer 0 used as buzzer sound generator
    // Timer 1 used as BPM/systick generator
    TMOD = 0x11;
    ET0 = 1;
    ET1 = 1;
    PT0 = 1; // Timer 0 has higher priority
    TR1 = 1;
    EA = 1;
}

void set_bpm(unsigned char bpm_index) {
    t1_reload_value = bpm_table[bpm_index];
}

void sound_buzz(unsigned char sound_index) {
    t0_reload_value = sound_table[sound_index];
    TH0 = t0_reload_value >> 8;
    TL0 = t0_reload_value; // Intended for articulation between same sounds
    TR0 = 1;
}

void sound_stop() {
    TR0 = 0;
    BUZZER = 0; // Eliminates DC bias
}

void music_tick() {
    if (music_tickflag == 1) {
        music_tickflag = 0;
        switch (music_status) {
            case MUSIC_PLAYING:
                while (music_progress == next_note_timestamp) {
                    current_sound = current_music[next_note].sound;
                    next_note++;
                    if (current_sound == END_SOUND) {
                        sound_stop();
                        music_status = MUSIC_END;
                        return;
                    }
                    else if (current_sound == NULL_SOUND) {
                        sound_stop();
                        next_note_timestamp = current_music[next_note].timestamp;
                    }
                    else if (current_sound >= BPM_CHANGE_90 && current_sound <= BPM_CHANGE_360) {
                        switch (current_sound) {
                            case BPM_CHANGE_90: set_bpm(BPM_90); break;
                            case BPM_CHANGE_180: set_bpm(BPM_180); break;
                            case BPM_CHANGE_360: set_bpm(BPM_360); break;
                        }
                        next_note_timestamp = current_music[next_note].timestamp;
                    }
                    else {
                        sound_buzz(current_sound);
                        next_note_timestamp = current_music[next_note].timestamp;
                    }
                }
                music_progress++;
                break;
            case MUSIC_END:
                sound_stop();
                break;
            case MUSIC_PAUSE:
                sound_stop();
                music_status = MUSIC_PAUSING;
                break;
            case MUSIC_PAUSING:
                break;
            case MUSIC_RESUME:
                if (current_sound != NULL_SOUND) sound_buzz(current_sound);
                music_status = MUSIC_PLAYING;
                break;
            case MUSIC_START:
                next_note = 0;
                music_progress = 0;
                next_note_timestamp = current_music[next_note].timestamp;
                current_sound = NULL_SOUND;
                music_status = MUSIC_PLAYING;
                break;
        }
    }
}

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

void ui_tick() {
    if (key_flag[0] == 1) { // Key 1 pressed
        key_flag[0] = 0;
        switch (ui_status) {
            case UI_MENU:
                current_music = music_list[selected_music_id];
                music_status = MUSIC_START;
                ui_status = UI_PLAYING;
                break;
            case UI_PLAYING:
                switch (music_status) {
                    case MUSIC_PLAYING:
                        music_status = MUSIC_PAUSE;
                        break;
                    case MUSIC_PAUSING:
                        music_status = MUSIC_RESUME;
                        break;
                    case MUSIC_END:
                        music_status = MUSIC_START;
                        break;
                }
        }
    }
    if (key_flag[1] == 1) { // Key 2 pressed
        key_flag[1] = 0;
        switch (ui_status) {
            case UI_MENU:
                selected_music_id--;
                if (selected_music_id == 255) selected_music_id = MAX_SONG_ID;
                break;
            case UI_PLAYING:
                break;
        }
    }
    if (key_flag[2] == 1) { // Key 3 pressed
        key_flag[2] = 0;
        switch (ui_status) {
            case UI_MENU:
                selected_music_id++;
                if (selected_music_id > MAX_SONG_ID) selected_music_id = 0;
                break;
            case UI_PLAYING:
                break;
        }
    }
    if (key_flag[3] == 1) { // Key 4 pressed
        key_flag[3] = 0;
        switch (ui_status) {
            case UI_MENU:
                break;
            case UI_PLAYING:
                music_status = MUSIC_END;
                ui_status = UI_MENU;
                break;
        }
    }
}

void lcd_tick() {
    unsigned char i;
    for (i = 0; i < 32; i++) lcd_buffer[i] = ' ';
    switch (ui_status) {
        case UI_MENU:
            display_add_element("#0 |", 0, 0);
            uitos(selected_music_id, strbuf);
            display_add_element(strbuf, 2, 1);
            
            display_add_element(music_entry[selected_music_id].music_name, 4, 0);
            
            uctoast(music_entry[selected_music_id].difficulty, strbuf);
            display_add_element(strbuf, 16, 0);
            
            uitos(music_entry[selected_music_id].music_bpm, strbuf);
            display_add_element(strbuf, 26, 0);
            display_add_element("BPM", 31, 1);
            
            break;
        case UI_PLAYING:
            display_add_element("#0 |", 0, 0);
            uitos(selected_music_id, strbuf);
            display_add_element(strbuf, 2, 1);
            
            display_add_element(music_entry[selected_music_id].music_name, 4, 0);
            
            switch (music_status) {
                case MUSIC_END: display_add_element("Ended", 16, 0); break;
                //case MUSIC_PAUSE: display_add_element("Pause", 16, 0); break;
                case MUSIC_PAUSING: display_add_element("Paused", 16, 0); break;
                //case MUSIC_RESUME: display_add_element("Resume", 16, 0); break;
                case MUSIC_PLAYING: display_add_element("Playin", 16, 0); break;
                //case MUSIC_START: display_add_element("Start", 16, 0); break;
            }
            
            display_add_element("0000/0000", 23, 0);
            uitos(music_progress, strbuf);
            display_add_element(strbuf, 26, 1);
            uitos(music_entry[selected_music_id].music_len, strbuf);
            display_add_element(strbuf, 31, 1);
            
            break;
    }
    
    display_update();
}

void status_init() {
    unsigned char i;
    ui_status = UI_MENU;
    selected_music_id = 0;
    music_progress = 0;
    current_sound = END_SOUND;
    music_status = MUSIC_END;
    set_bpm(BPM_180);
    for (i = 0; i < 4; i++) {
        key_status[i] = KEY_UP;
        //key_tickcount[i] = 0;
        key_flag[i] = 0;
    }
    music_tickflag = 0;
    key_tickflag = 0;
    KEY1 = 1;
    KEY2 = 1;
    KEY3 = 1;
    KEY4 = 1;
}

void main() {
    timer_init();
    status_init();
    lcd_init();
    while (1) {
        key_tick_simplified();
        ui_tick();
        music_tick();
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
    music_tickflag = 1;
    // music2_tickflag = 1;
    key_tickflag = 1;
}