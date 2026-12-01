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
    46345,  // BPM 180
    55945
};
#endif

#ifdef _12_MHZ

#endif

code unsigned char angel_dream_intro[][2] = {
    {NULL_SOUND, N_1},
    {G4, N_4}, {C5, N_2}, {B4, N_8}, {C5, N_4}, {D5, N_4}, {C5, N_4}, {C5, D_4}, // Hareno hino sora
    {G4, N_4}, {A4, N_2}, {A4, N_8}, {B4, N_8}, {C5, N_8}, {E5, N_4}, {D5, N_4}, {D5, D_4}, // Kimochiwo utsushite
    {END_SOUND, 0}
};

code unsigned char angel_dream_climax[][2] = {
    {NULL_SOUND, N_1},
    {A5, N_4}, {A5, N_4}, {Ab5, N_4}, {A5, N_8}, {B5, N_4}, {A5, N_8}, {Db6, N_4}, {A5, N_4}, {NULL_SOUND, N_4}, // Teto tewo tsunaide
    {A5, N_4}, {A5, N_4}, {Ab5, N_4}, {A5, N_8}, {B5, N_4}, {A5, N_8}, {Db6, N_4}, {A5, N_4}, {NULL_SOUND, N_4}, // Miraie tobidasou
    {A5, N_4}, {A5, N_4}, {Ab5, N_4}, {A5, N_8}, {B5, N_4}, {A5, N_8}, {Db6, N_4}, {A5, N_4}, {Gb5, N_8}, {A5, N_8}, // Onnaji yumeno iro
    {B5, N_4}, {A5, N_8}, {Db6, N_4}, {B5, N_8}, {A5, N_8 - 1}, {NULL_SOUND, 1}, {A5, N_8}, {A5, D_2}, {NULL_SOUND, N_4}, // Tadoritsukerukara
    {A5, N_4}, {A5, N_4}, {Ab5, N_4}, {A5, N_8}, {B5, N_4}, {A5, N_8}, {Db6, N_4}, {A5, N_4}, {NULL_SOUND, N_4}, // Meto mewo awasete
    {A5, N_4}, {A5, N_4}, {Ab5, N_4}, {A5, N_8}, {B5, N_4}, {A5, N_8}, {Db6, N_4}, {A5, N_4}, {NULL_SOUND, N_4}, // Yuukiwo wakeaou
    {A5, N_4}, {A5, N_4}, {Ab5, N_4}, {A5, N_8}, {B5, N_4}, {A5, N_8}, {Db6, N_4}, {A5, N_4}, {Gb5, N_8}, {A5, N_8}, // Kodouno rizumude
    {B5, N_4}, {A5, N_8}, {Db6, N_4}, {B5, N_8}, {A5, N_8 - 1}, {NULL_SOUND, 1}, {A5, N_8}, {A5, D_2}, {NULL_SOUND, N_4}, // Rarara utaimashou
    {END_SOUND, 0}
};

unsigned int t0_reload_value;
unsigned int t1_reload_value;
unsigned char current_note, current_sound, sound_duration_left;
bit music_end;
unsigned char (*music)[2];

void timer_init() {
    // Timer 0 used as buzzer sound generator
    // Timer 1 used as BPM/systick generator
    TMOD = 0x11;
    ET0 = 1;
    ET1 = 1;
    EA = 1;
}

void set_bpm(unsigned char bpm_index) {
    t1_reload_value = bpm_table[bpm_index];
}

void music_start(unsigned char (*music_data)[2]) {
    music = music_data;
    current_note = 0;
    sound_duration_left = music[0][1];
    TR1 = 1;
    music_end = 0;
}

void music_stop() {
    TR1 = 0;
}

void sound_buzz(unsigned char sound_index) {
    t0_reload_value = sound_table[sound_index];
    TR0 = 1;
}

void sound_stop() {
    TR0 = 0;
    BUZZER = 1; // Eliminates DC bias
}

void music_tick() {
    if (sound_duration_left == 0 && music_end == 0) {
        current_note++;
        current_sound = music[current_note][0];
        if (current_sound == BPM_CHANGE) {
            set_bpm(music[current_note][1]);
            current_note++;
            current_sound = music[current_note][0];
        }
        if (current_sound == END_SOUND) {
            music_stop();
            sound_stop();
            music_end = 1;
            return;
        }
        else if (current_sound == NULL_SOUND) {
            sound_stop();
            sound_duration_left = music[current_note][1];
        }
        else {
            sound_buzz(current_sound);
            sound_duration_left = music[current_note][1];
        }
    }
}

void main() {
    timer_init();
    set_bpm(BPM_180);
//    music_start(angel_dream_start);
//    while (music_end == 0) {
//        music_tick();
//    }
    music_start(angel_dream_intro);
    while (music_end == 0) {
        music_tick();
    }
}

void timer0_isr() interrupt 1 {
    BUZZER = !BUZZER;
    TH0 = (unsigned char)(t0_reload_value >> 8);
    TL0 = (unsigned char)(t0_reload_value);
}

void timer1_isr() interrupt 3 {
    sound_duration_left--;
    TH1 = (unsigned char)(t1_reload_value >> 8);
    TL1 = (unsigned char)(t1_reload_value);
}