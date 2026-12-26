#include "data.h"
#include "music.h"
#include "chart.h"

// total size: 401 bytes
#define ANGEL_DREAM_CLIMAX_OFFSET 0x000000
#define ANGEL_DREAM_CLIMAX_SIZE   160
#define ANGEL_DREAM_CLIMAX_CHART_OFFSET 0x0000A0
#define ANGEL_DREAM_CLIMAX_CHART_SIZE   65
#define ANGEL_DREAM_INTRO_OFFSET 0x0000E1
#define ANGEL_DREAM_INTRO_SIZE   52
#define ANGEL_DREAM_INTRO_CHART_OFFSET 0x000115
#define ANGEL_DREAM_INTRO_CHART_SIZE   16
#define MODE_SELECT_BGM_OFFSET 0x000125
#define MODE_SELECT_BGM_SIZE   74
#define TITLE_BGM_OFFSET 0x00016F
#define TITLE_BGM_SIZE   34

unsigned char serbuf[4];

code music_entry_t music_entry[] = {
    {"Angel Dream Intro", 180, 4, 512, 9, 49, BPM_180, 667},
    {"Angel Dream Climax", 180, 6, 1280, 9, 49, BPM_180, 157},
    {"Angel Dream Climax Superslow", 57, 3, 1280, 9, 49, BPM_57, 157},
    {"Angel Dream Climax Slow", 90, 5, 1280, 9, 49, BPM_90, 157},
    {"Angel Dream Climax Fast", 360, 8, 1280, 9, 49, BPM_360, 157},
    {"Angel Dream Climax Superfast", 999, 10, 1280, 9, 49, BPM_720, 157}
};

code music_ptr_p music_list[] = {
    ANGEL_DREAM_INTRO_OFFSET,
    ANGEL_DREAM_CLIMAX_OFFSET,
    ANGEL_DREAM_CLIMAX_OFFSET,
    ANGEL_DREAM_CLIMAX_OFFSET,
    ANGEL_DREAM_CLIMAX_OFFSET,
    ANGEL_DREAM_CLIMAX_OFFSET,
    
    TITLE_BGM_OFFSET,
    MODE_SELECT_BGM_OFFSET
};

code chart_ptr_p chart_list[] = {
    ANGEL_DREAM_INTRO_CHART_OFFSET,
    ANGEL_DREAM_CLIMAX_CHART_OFFSET,
    ANGEL_DREAM_CLIMAX_CHART_OFFSET,
    ANGEL_DREAM_CLIMAX_CHART_OFFSET,
    ANGEL_DREAM_CLIMAX_CHART_OFFSET,
    ANGEL_DREAM_CLIMAX_CHART_OFFSET
};

//code music_ptr_p music_list[] = {
//    angel_dream_intro,
//    angel_dream_climax,
//    angel_dream_climax_superslow,
//    angel_dream_climax_slow,
//    angel_dream_climax_fast,
//    angel_dream_climax_superfast,
//    
//    title_bgm,
//    mode_select_bgm
//};

//code chart_ptr_p chart_list[] = {
//    angel_dream_intro_chart,
//    angel_dream_climax_chart,
//    angel_dream_climax_chart,
//    angel_dream_climax_chart,
//    angel_dream_climax_chart,
//    angel_dream_climax_chart
//};

/*

code music_data_t angel_dream_intro = {
    {BPM_CHANGE, BPM_180},
    {C5, 0}, {NULL_SOUND, 1}, {C5, 15}, {NULL_SOUND, 1}, {C5, 15}, {NULL_SOUND, 1}, {C5, 15}, {NULL_SOUND, 1},
    {G4, 79}, {C5, 16}, {B4, 32}, {C5, 8}, {D5, 16}, {C5, 16}, {C5, 8}, // Hareno hino sora
    {G4, 32}, {A4, 16}, {A4, 32}, {B4, 8}, {C5, 8}, {E5, 8}, {D5, 16}, {D5, 8}, {NULL_SOUND, 32}, // Kimochiwo utsushite
    {END_SOUND, 128}
};

code chart_data_t angel_dream_intro_chart = {
    128, 16, 32, 8, 16, 16, 8,
    32, 16, 32, 8, 8, 8, 16, 8,
    END_CHART
};

code music_data_t angel_dream_climax = {
    {BPM_CHANGE, BPM_180},
    {C5, 0}, {NULL_SOUND, 1}, {C5, 15}, {NULL_SOUND, 1}, {C5, 15}, {NULL_SOUND, 1}, {C5, 15}, {NULL_SOUND, 1},
    {A4, 79}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {NULL_SOUND, 16}, // Teto tewo tsunaide
    {A4, 16}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {NULL_SOUND, 16}, // Miraie tobidasou
    {A4, 16}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {Gb4, 16}, {A4, 8}, // Onnaji yumeno iro
    {B4, 8}, {A4, 16}, {Db5, 8}, {B4, 16}, {A4, 8}, {A4, 8}, {NULL_SOUND, 56}, // Tadoritsukerukara
    {A4, 16}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {NULL_SOUND, 16}, // Meto mewo awasete
    {A4, 16}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {NULL_SOUND, 16}, // Yuukiwo wakeaou
    {A4, 16}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {Gb4, 16}, {A4, 8}, // Kodouno rizumude
    {B4, 8}, {A4, 16}, {Db5, 8}, {B4, 16}, {A4, 8}, {A4, 8}, {NULL_SOUND, 72}, // Rarara utaimashou
    {END_SOUND, 128}
};

code chart_data_t angel_dream_climax_chart = {
    128, 16, 16, 16, 8, 16, 8, 16,
    32, 16, 16, 16, 8, 16, 8, 16,
    32, 16, 16, 16, 8, 16, 8, 16, 16, 8,
    8, 16, 8, 16, 8, 8,
    72, 16, 16, 16, 8, 16, 8, 16,
    32, 16, 16, 16, 8, 16, 8, 16,
    32, 16, 16, 16, 8, 16, 8, 16, 16, 8,
    8, 16, 8, 16, 8, 8,
    END_CHART
};

code music_data_t angel_dream_climax_superslow = {
    {BPM_CHANGE, BPM_57},
    {C5, 0}, {NULL_SOUND, 1}, {C5, 15}, {NULL_SOUND, 1}, {C5, 15}, {NULL_SOUND, 1}, {C5, 15}, {NULL_SOUND, 1},
    {A4, 79}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {NULL_SOUND, 16}, // Teto tewo tsunaide
    {A4, 16}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {NULL_SOUND, 16}, // Miraie tobidasou
    {A4, 16}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {Gb4, 16}, {A4, 8}, // Onnaji yumeno iro
    {B4, 8}, {A4, 16}, {Db5, 8}, {B4, 16}, {A4, 8}, {A4, 8}, {NULL_SOUND, 56}, // Tadoritsukerukara
    {A4, 16}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {NULL_SOUND, 16}, // Meto mewo awasete
    {A4, 16}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {NULL_SOUND, 16}, // Yuukiwo wakeaou
    {A4, 16}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {Gb4, 16}, {A4, 8}, // Kodouno rizumude
    {B4, 8}, {A4, 16}, {Db5, 8}, {B4, 16}, {A4, 8}, {A4, 8}, {NULL_SOUND, 72}, // Rarara utaimashou
    {END_SOUND, 128}
};

code music_data_t angel_dream_climax_slow = {
    {BPM_CHANGE, BPM_90},
    {C5, 0}, {NULL_SOUND, 1}, {C5, 15}, {NULL_SOUND, 1}, {C5, 15}, {NULL_SOUND, 1}, {C5, 15}, {NULL_SOUND, 1},
    {A4, 79}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {NULL_SOUND, 16}, // Teto tewo tsunaide
    {A4, 16}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {NULL_SOUND, 16}, // Miraie tobidasou
    {A4, 16}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {Gb4, 16}, {A4, 8}, // Onnaji yumeno iro
    {B4, 8}, {A4, 16}, {Db5, 8}, {B4, 16}, {A4, 8}, {A4, 8}, {NULL_SOUND, 56}, // Tadoritsukerukara
    {A4, 16}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {NULL_SOUND, 16}, // Meto mewo awasete
    {A4, 16}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {NULL_SOUND, 16}, // Yuukiwo wakeaou
    {A4, 16}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {Gb4, 16}, {A4, 8}, // Kodouno rizumude
    {B4, 8}, {A4, 16}, {Db5, 8}, {B4, 16}, {A4, 8}, {A4, 8}, {NULL_SOUND, 72}, // Rarara utaimashou
    {END_SOUND, 128}
};

code music_data_t angel_dream_climax_fast = {
    {BPM_CHANGE, BPM_360},
    {C5, 0}, {NULL_SOUND, 1}, {C5, 15}, {NULL_SOUND, 1}, {C5, 15}, {NULL_SOUND, 1}, {C5, 15}, {NULL_SOUND, 1},
    {A4, 79}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {NULL_SOUND, 16}, // Teto tewo tsunaide
    {A4, 16}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {NULL_SOUND, 16}, // Miraie tobidasou
    {A4, 16}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {Gb4, 16}, {A4, 8}, // Onnaji yumeno iro
    {B4, 8}, {A4, 16}, {Db5, 8}, {B4, 16}, {A4, 8}, {A4, 8}, {NULL_SOUND, 56}, // Tadoritsukerukara
    {A4, 16}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {NULL_SOUND, 16}, // Meto mewo awasete
    {A4, 16}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {NULL_SOUND, 16}, // Yuukiwo wakeaou
    {A4, 16}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {Gb4, 16}, {A4, 8}, // Kodouno rizumude
    {B4, 8}, {A4, 16}, {Db5, 8}, {B4, 16}, {A4, 8}, {A4, 8}, {NULL_SOUND, 72}, // Rarara utaimashou
    {END_SOUND, 128}
};

code music_data_t angel_dream_climax_superfast = {
    {BPM_CHANGE, BPM_720},
    {C5, 0}, {NULL_SOUND, 1}, {C5, 15}, {NULL_SOUND, 1}, {C5, 15}, {NULL_SOUND, 1}, {C5, 15}, {NULL_SOUND, 1},
    {A4, 79}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {NULL_SOUND, 16}, // Teto tewo tsunaide
    {A4, 16}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {NULL_SOUND, 16}, // Miraie tobidasou
    {A4, 16}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {Gb4, 16}, {A4, 8}, // Onnaji yumeno iro
    {B4, 8}, {A4, 16}, {Db5, 8}, {B4, 16}, {A4, 8}, {A4, 8}, {NULL_SOUND, 56}, // Tadoritsukerukara
    {A4, 16}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {NULL_SOUND, 16}, // Meto mewo awasete
    {A4, 16}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {NULL_SOUND, 16}, // Yuukiwo wakeaou
    {A4, 16}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {Gb4, 16}, {A4, 8}, // Kodouno rizumude
    {B4, 8}, {A4, 16}, {Db5, 8}, {B4, 16}, {A4, 8}, {A4, 8}, {NULL_SOUND, 72}, // Rarara utaimashou
    {END_SOUND, 128}
};

code music_data_t title_bgm = {
    {BPM_CHANGE, BPM_180},
    {G4, 0}, {C5, 32}, {B4, 64}, {C5, 16}, {D5, 32}, {C5, 32}, {C5, 16}, // Hareno hino sora
    {G4, 64}, {A4, 32}, {A4, 64}, {B4, 16}, {C5, 16}, {E5, 16}, {D5, 32}, {D5, 16}, // Kimochiwo utsushite
    {RESTART_SOUND, 64}
};

code music_data_t mode_select_bgm = {
    {BPM_CHANGE, BPM_180},
    {A4, 0}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {NULL_SOUND, 16}, // Meto mewo awasete
    {A4, 16}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {NULL_SOUND, 16}, // Yuukiwo wakeaou
    {A4, 16}, {A4, 16}, {Ab4, 16}, {A4, 16}, {B4, 8}, {A4, 16}, {Db5, 8}, {A4, 16}, {Gb4, 16}, {A4, 8}, // Kodouno rizumude
    {B4, 8}, {A4, 16}, {Db5, 8}, {B4, 16}, {A4, 8}, {A4, 8}, {NULL_SOUND, 56}, // Rarara utaimashou
    {RESTART_SOUND, 16}
};

*/