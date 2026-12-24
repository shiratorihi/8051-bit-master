#ifndef __MUSIC_H__
#define __MUSIC_H__
#endif

#include <STC89C5xRC.H>

#define BUZZER P21

#define C3 0
#define Db3 1
#define D3 2
#define Eb3 3
#define E3 4
#define F3 5
#define Gb3 6
#define G3 7
#define Ab3 8
#define A3 9
#define Bb3 10
#define B3 11
#define C4 12
#define Db4 13
#define D4 14
#define Eb4 15
#define E4 16
#define F4 17
#define Gb4 18
#define G4 19
#define Ab4 20
#define A4 21
#define Bb4 22
#define B4 23
#define C5 24
#define Db5 25
#define D5 26
#define Eb5 27
#define E5 28
#define F5 29
#define Gb5 30
#define G5 31
#define Ab5 32
#define A5 33
#define Bb5 34
#define B5 35
#define C6 36

//#define BPM_CHANGE_57 248
//#define BPM_CHANGE_90 249
//#define BPM_CHANGE_180 250
//#define BPM_CHANGE_321 251
//#define BPM_CHANGE_360 252
//#define BPM_CHANGE_720 253
#define RESTART_SOUND 252
#define BPM_CHANGE 253
#define NULL_SOUND 254
#define END_SOUND 255

#define BPM_57 0
#define BPM_90 1
#define BPM_180 2
#define BPM_321 3
#define BPM_360 4
#define BPM_720 5

#define MUSIC_END 0
#define MUSIC_PAUSE 1
#define MUSIC_PAUSING 2
#define MUSIC_RESUME 3
#define MUSIC_PLAYING 4
#define MUSIC_START 5
#define MUSIC_ENDING 6
#define MUSIC_PREVIEW_START 7

typedef unsigned char music_data_t[][2];

#define NOTE 0
#define DTIME 1

typedef unsigned char (code *music_ptr_p)[2];  // Necessary or it will use addr instead of data

extern code music_ptr_p music_list[];
extern music_ptr_p current_music;

extern unsigned int music_progress;
extern unsigned char music_status;

typedef struct {
    unsigned char code *music_name;
    unsigned int music_bpm;
    unsigned char difficulty;
    unsigned int music_len;
    unsigned int music_preview_startnote;
    unsigned int music_preview_startpg;
    unsigned char music_bpm_id;
    unsigned int score_std;
} music_entry_t;

extern code music_entry_t music_entry[];
extern code unsigned int sound_table[];
extern code unsigned int bpm_table[];

extern unsigned int t0_reload_value;
extern unsigned int t1_reload_value;
extern unsigned char current_sound;
extern unsigned int music_progress;
extern unsigned int next_note, next_note_timestamp;

void set_bpm(unsigned char bpm_index);
void music_tick();
void music_init();