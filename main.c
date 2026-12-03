#include <STC89C5xRC.H>

#define BUZZER P25

#define _11_0592MHZ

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

#define BPM_CHANGE 253
#define NULL_SOUND 254
#define END_SOUND 255

#define BPM_90 0
#define BPM_180 1
#define BPM_360 2

#define N_64 1
#define N_32 2
#define D_32 3
#define N_16 4
#define D_16 6
#define N_8 8
#define D_8 12
#define N_4 16
#define D_4 24
#define N_2 32
#define D_2 48
#define N_1 64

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

#endif

code unsigned char angel_dream_intro[][2] = {
    {NULL_SOUND, N_4}, {BPM_CHANGE, BPM_180},
    {C5, 1}, {NULL_SOUND, N_4 - 1}, {C5, 1}, {NULL_SOUND, N_4 - 1}, {C5, 1}, {NULL_SOUND, N_4 - 1}, {C5, 1}, {NULL_SOUND, N_1},
    {G4, N_4}, {C5, N_2}, {B4, N_8}, {C5, N_4}, {D5, N_4}, {C5, N_8}, {C5, N_2}, // Hareno hino sora
    {G4, N_4}, {A4, N_2}, {A4, N_8}, {B4, N_8}, {C5, N_8}, {E5, N_4}, {D5, N_8}, {D5, N_2}, // Kimochiwo utsushite
    {END_SOUND, 0}
};

code unsigned char angel_dream_climax[][2] = {
    {NULL_SOUND, N_4}, {BPM_CHANGE, BPM_180},
    {C5, 1}, {NULL_SOUND, N_4 - 1}, {C5, 1}, {NULL_SOUND, N_4 - 1}, {C5, 1}, {NULL_SOUND, N_4 - 1}, {C5, 1}, {NULL_SOUND, N_4 - 1}, {NULL_SOUND, N_1},
    {A5, N_4}, {A5, N_4}, {Ab5, N_4}, {A5, N_8}, {B5, N_4}, {A5, N_8}, {Db6, N_4}, {A5, N_4}, {NULL_SOUND, N_4}, // Teto tewo tsunaide
    {A5, N_4}, {A5, N_4}, {Ab5, N_4}, {A5, N_8}, {B5, N_4}, {A5, N_8}, {Db6, N_4}, {A5, N_4}, {NULL_SOUND, N_4}, // Miraie tobidasou
    {A5, N_4}, {A5, N_4}, {Ab5, N_4}, {A5, N_8}, {B5, N_4}, {A5, N_8}, {Db6, N_4}, {A5, N_4}, {Gb5, N_8}, {A5, N_8}, // Onnaji yumeno iro
    {B5, N_4}, {A5, N_8}, {Db6, N_4}, {B5, N_8}, {A5, N_8}, {A5, N_8 + D_2}, {NULL_SOUND, N_4}, // Tadoritsukerukara
    {A5, N_4}, {A5, N_4}, {Ab5, N_4}, {A5, N_8}, {B5, N_4}, {A5, N_8}, {Db6, N_4}, {A5, N_4}, {NULL_SOUND, N_4}, // Meto mewo awasete
    {A5, N_4}, {A5, N_4}, {Ab5, N_4}, {A5, N_8}, {B5, N_4}, {A5, N_8}, {Db6, N_4}, {A5, N_4}, {NULL_SOUND, N_4}, // Yuukiwo wakeaou
    {A5, N_4}, {A5, N_4}, {Ab5, N_4}, {A5, N_8}, {B5, N_4}, {A5, N_8}, {Db6, N_4}, {A5, N_4}, {Gb5, N_8}, {A5, N_8}, // Kodouno rizumude
    {B5, N_4}, {A5, N_8}, {Db6, N_4}, {B5, N_8}, {A5, N_8}, {A5, N_8 + D_2}, {NULL_SOUND, N_4}, // Rarara utaimashou
    {END_SOUND, 0}
};

typedef unsigned char (*music_ptr_p)[2];
music_ptr_p music_list[] = {
    angel_dream_intro,
    angel_dream_climax
};
#define ANGEL_DREAM_INTRO 0
#define ANGEL_DREAM_CLIMAX 1
#define MAX_SONG_ID 1

typedef struct {
    unsigned char *music_name;
    unsigned char music_id;
    unsigned char *bpm_name;
    unsigned char difficulty;
} music_entry_t;

code music_entry_t music_entry[] = {
    {"Angel Dream Intro", 0, "180", 5},
    {"Angel Dream Climax", 1, "180", 6}
};

unsigned char selected_music_id;

music_ptr_p current_music;

unsigned int t0_reload_value;
unsigned int t1_reload_value;
unsigned char current_note, current_sound, sound_duration_left, paused_sound_duration;

unsigned char music_status;
bit music_tickflag;
#define MUSIC_END 0
#define MUSIC_PAUSE 1
#define MUSIC_PAUSING 2
#define MUSIC_RESUME 3
#define MUSIC_PLAYING 4
#define MUSIC_START 5

unsigned char key[4];
unsigned char key_status[4];
unsigned char key_tickcount[4];
unsigned char key_flag[4];
bit key_tickflag;
#define KEY1 P31
#define KEY1ID 0
#define KEY2 P30
#define KEY2ID 1
#define KEY3 P32
#define KEY3ID 2
#define KEY4 P33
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
    BUZZER = 1; // Eliminates DC bias
}

void music_tick() {
    if (music_tickflag == 1) {
        music_tickflag = 0;
        switch (music_status) {
            case MUSIC_PLAYING:
                if (sound_duration_left == 0) {
                    current_note++;
                    current_sound = current_music[current_note][0];
                    if (current_sound == BPM_CHANGE) {
                        set_bpm(current_music[current_note][1]);
                        current_note++;
                        current_sound = current_music[current_note][0];
                    }
                    if (current_sound == END_SOUND) {
                        sound_stop();
                        music_status = MUSIC_END;
                        return;
                    }
                    else if (current_sound == NULL_SOUND) {
                        sound_stop();
                        sound_duration_left = current_music[current_note][1];
                    }
                    else {
                        sound_buzz(current_sound);
                        sound_duration_left = current_music[current_note][1];
                    }
                }
                sound_duration_left--;
                break;
            case MUSIC_END:
                sound_stop();
                break;
            case MUSIC_PAUSE:
                paused_sound_duration = sound_duration_left;
                sound_stop();
                music_status = MUSIC_PAUSING;
                break;
            case MUSIC_PAUSING:
                break;
            case MUSIC_RESUME:
                sound_duration_left = paused_sound_duration;
                if (current_sound != NULL_SOUND) sound_buzz(current_sound);
                music_status = MUSIC_PLAYING;
                break;
            case MUSIC_START:
                current_note = 0;
                current_sound = NULL_SOUND;
                sound_duration_left = current_music[current_note][1];
                music_status = MUSIC_PLAYING;
                break;
        }
    }
}

void key_tick() {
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
                    if (key[i] == 0) key_tickcount[i]++;
                    else key_tickcount[i] = 0;
                    if (key_tickcount[i] >= 2) {
                        key_tickcount[i] = 0;
                        key_status[i] = KEY_PRESSED;
                    }
                    break;
                case KEY_PRESSED:
                    key_status[i] = KEY_DOWN;
                    key_flag[i] = 1;
                    break;
                case KEY_DOWN:
                    if (key[i] == 1) key_tickcount[i]++;
                    else key_tickcount[i] = 0;
                    if (key_tickcount[i] >= 2) {
                        key_tickcount[i] = 0;
                        key_status[i] = KEY_LIFTED;
                    }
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

void status_init() {
    unsigned char i;
    ui_status = UI_MENU;
    selected_music_id = 0;
    music_status = MUSIC_END;
    set_bpm(BPM_180);
    for (i = 0; i < 4; i++) {
        key_status[i] = KEY_UP;
        key_tickcount[i] = 0;
        key_flag[i] = 0;
    }
    music_tickflag = 0;
    key_tickflag = 0;
    P3 = 0xFF;
}

void main() {
    timer_init();
    status_init();
    while (1) {
        key_tick();
        ui_tick();
        music_tick();
    }
}

void timer0_isr() interrupt 1 {
    BUZZER = !BUZZER;
    TH0 = (unsigned char)(t0_reload_value >> 8);
    TL0 = (unsigned char)(t0_reload_value);
}

void timer1_isr() interrupt 3 {
    music_tickflag = 1;
    key_tickflag = 1;
    TH1 = (unsigned char)(t1_reload_value >> 8);
    TL1 = (unsigned char)(t1_reload_value);
}