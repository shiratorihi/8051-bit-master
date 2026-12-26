#include "music.h"
#include "ui.h"
//#include "data.h"
#include "w25qxx.h"

//#define _11_0592MHZ
#define _12_MHZ

#ifdef _11_0592MHZ
code unsigned int sound_table[] = {
    62022, 62220, 62407, 62583, 62749, 62906, 63054, 63194, 63326, 63450, 63568, 63679, // C3 to B3
    63784, 63883, 63976, 64064, 64147, 64226, 64300, 64369, 64435, 64498, 64556, 64612, // C4 to B4
    64664, 64714, 64760, 64804, 64846, 64885, 64922, 64957, 64990, 65021, 65051, 65078, // C5 to B5
    65105 // C6
};

code unsigned int bpm_table[] = {
    // Overflow rate equ. 64th note with 4/4 time
    0,     // BPM 53
    27145, // BPM 90
    46345, // BPM 180
    55945, // BPM 360
    60745  // BPM 720
};
#endif

#ifdef _12_MHZ
code unsigned int sound_table[] = {
    61722, 61937, 62140, 62331, 62511, 62681, 62842, 62994, 63137, 63272, 63400, 63520, // C3 to B3
    63634, 63741, 63842, 63938, 64028, 64113, 64194, 64269, 64341, 64409, 64472, 64533, // C4 to B4
    64589, 64643, 64694, 64741, 64787, 64829, 64869, 64907, 64943, 64977, 65009, 65039, // C5 to B5
    65067 // C6
};

code unsigned int bpm_table[] = {
    // Overflow rate equ. 64th note with 4/4 time
    0,     // BPM 57
    23878, // BPM 90
    44712, // BPM 180
    53863, // BPM 321
    55128, // BPM 360
    60337  // BPM 720
};
#endif


music_ptr_p current_music;

unsigned int t0_reload_value;
unsigned int t1_reload_value;
unsigned char current_sound;
unsigned int music_progress;
unsigned int next_note, next_note_timestamp;

unsigned char music_status;

unsigned char music_buf[2];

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
    switch (music_status) {
        case MUSIC_PLAYING:
            while (music_progress == next_note_timestamp) {
                //w25qxx_read(current_music + next_note * 2, music_buf, 2);
                
                //current_sound = current_music[next_note][NOTE];
                current_sound = music_buf[NOTE];
                next_note++;
                w25qxx_read(current_music + next_note * 2, music_buf, 2);
                if (current_sound == END_SOUND) {
                    sound_stop();
                    music_status = MUSIC_END;
                    return;
                }
                else if (current_sound == NULL_SOUND) {
                    sound_stop();
                    //next_note_timestamp += current_music[next_note][DTIME];
                }
                else if (current_sound == RESTART_SOUND) {
                    music_status = MUSIC_START;
                    return;
                }
                else {
                    sound_buzz(current_sound);
                    //next_note_timestamp += current_music[next_note][DTIME];
                }
                //while (current_music[next_note][NOTE] == BPM_CHANGE) {
                while (music_buf[NOTE] == BPM_CHANGE) {
                    set_bpm(music_buf[DTIME]);
                    next_note++;
                    w25qxx_read(current_music + next_note * 2, music_buf, 2);
                }
                next_note_timestamp += music_buf[DTIME];
            }
            music_progress++;
            break;
        case MUSIC_END:
            sound_stop();
            set_bpm(BPM_180);
            music_status = MUSIC_ENDING;
            break;
        case MUSIC_ENDING:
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
            w25qxx_read(current_music + next_note * 2, music_buf, 2);
            
            while (music_buf[NOTE] == BPM_CHANGE) {
                set_bpm(music_buf[DTIME]);
                next_note++;
                w25qxx_read(current_music + next_note * 2, music_buf, 2);
            }
            
            next_note_timestamp = music_buf[DTIME];
            current_sound = NULL_SOUND;
            music_status = MUSIC_PLAYING;
            break;
        case MUSIC_PREVIEW_START:
            sound_stop();
            set_bpm(music_entry[selected_id].music_bpm_id);
            next_note = music_entry[selected_id].music_preview_startnote;
            music_progress = 0;
            w25qxx_read(current_music + next_note * 2, music_buf, 2);
            
            while (music_buf[NOTE] == BPM_CHANGE) {
                set_bpm(music_buf[DTIME]);
                next_note++;
                w25qxx_read(current_music + next_note * 2, music_buf, 2);
            }
            
            next_note_timestamp = 16;
            music_status = MUSIC_PLAYING;
            break;
    }
}

void music_init() {
    //selected_id = 0;
    //music_progress = 0;
    current_sound = END_SOUND;
    //music_status = MUSIC_END; // MUSIC_END is 0
    set_bpm(BPM_180);
}