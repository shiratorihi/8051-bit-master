#include "data.h"
#include "music.h"
#include "chart.h"

code music_data_t angel_dream_intro = {
    {BPM_CHANGE, BPM_180},
    {C5, 0}, {NULL_SOUND, 1}, {C5, 15}, {NULL_SOUND, 1}, {C5, 15}, {NULL_SOUND, 1}, {C5, 15}, {NULL_SOUND, 1},
    {G4, 79}, {C5, 16}, {B4, 32}, {C5, 8}, {D5, 16}, {C5, 16}, {C5, 8}, // Hareno hino sora
    {G4, 32}, {A4, 16}, {A4, 32}, {B4, 8}, {C5, 8}, {E5, 8}, {D5, 16}, {D5, 8}, // Kimochiwo utsushite
    {END_SOUND, 32}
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
    {B4, 8}, {A4, 16}, {Db5, 8}, {B4, 16}, {A4, 8}, {A4, 8}, {NULL_SOUND, 56}, // Rarara utaimashou
    {END_SOUND, 16}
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
    {B4, 8}, {A4, 16}, {Db5, 8}, {B4, 16}, {A4, 8}, {A4, 8}, {NULL_SOUND, 56}, // Rarara utaimashou
    {END_SOUND, 16}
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
    {B4, 8}, {A4, 16}, {Db5, 8}, {B4, 16}, {A4, 8}, {A4, 8}, {NULL_SOUND, 56}, // Rarara utaimashou
    {END_SOUND, 16}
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
    {B4, 8}, {A4, 16}, {Db5, 8}, {B4, 16}, {A4, 8}, {A4, 8}, {NULL_SOUND, 56}, // Rarara utaimashou
    {END_SOUND, 16}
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
    {B4, 8}, {A4, 16}, {Db5, 8}, {B4, 16}, {A4, 8}, {A4, 8}, {NULL_SOUND, 56}, // Rarara utaimashou
    {END_SOUND, 16}
};

code music_ptr_p music_list[] = {
    angel_dream_intro,
    angel_dream_climax,
    angel_dream_climax_superslow,
    angel_dream_climax_slow,
    angel_dream_climax_fast,
    angel_dream_climax_superfast
};

code chart_ptr_p chart_list[] = {
    angel_dream_climax_chart,
    angel_dream_climax_chart,
    angel_dream_climax_chart,
    angel_dream_climax_chart,
    angel_dream_climax_chart,
    angel_dream_climax_chart
};

code music_entry_t music_entry[] = {
    {"Angel Dream Intro", 180, 4, 384},
    {"Angel Dream Climax", 180, 6, 1152},
    {"Angel Dream Climax Superslow", 57, 3, 1152},
    {"Angel Dream Climax Slow", 90, 5, 1152},
    {"Angel Dream Climax Fast", 360, 8, 1152},
    {"Angel Dream Climax Superfast", 999, 10, 1152}
};