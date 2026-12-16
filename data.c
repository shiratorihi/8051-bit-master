#include "data.h"
#include "music.h"
#include "chart.h"

code music_data_t angel_dream_intro[] = {
    {BPM_CHANGE_180, 0},
    {C5, 0}, {NULL_SOUND, 1}, {C5, 16}, {NULL_SOUND, 17}, {C5, 32}, {NULL_SOUND, 33}, {C5, 48}, {NULL_SOUND, 49},
    {G4, 128}, {C5, 144}, {B4, 176}, {C5, 184}, {D5, 200}, {C5, 216}, {C5, 224}, // Hareno hino sora
    {G4, 256}, {A4, 272}, {A4, 304}, {B4, 312}, {C5, 320}, {E5, 328}, {D5, 344}, {D5, 352}, // Kimochiwo utsushite
    {END_SOUND, 384}
};

code music_data_t angel_dream_climax[] = {
    {BPM_CHANGE_180, 0},
    {C5, 0}, {NULL_SOUND, 1}, {C5, 16}, {NULL_SOUND, 17}, {C5, 32}, {NULL_SOUND, 33}, {C5, 48}, {NULL_SOUND, 49},
    {A4, 128}, {A4, 144}, {Ab4, 160}, {A4, 176}, {B4, 184}, {A4, 200}, {Db5, 208}, {A4, 224}, {NULL_SOUND, 240}, // Teto tewo tsunaide
    {A4, 256}, {A4, 272}, {Ab4, 288}, {A4, 304}, {B4, 312}, {A4, 328}, {Db5, 336}, {A4, 352}, {NULL_SOUND, 368}, // Miraie tobidasou
    {A4, 384}, {A4, 400}, {Ab4, 416}, {A4, 432}, {B4, 440}, {A4, 456}, {Db5, 464}, {A4, 480}, {Gb4, 496}, {A4, 504}, // Onnaji yumeno iro
    {B4, 512}, {A4, 528}, {Db5, 536}, {B4, 552}, {A4, 560}, {A4, 568}, {NULL_SOUND, 624}, // Tadoritsukerukara
    {A4, 640}, {A4, 656}, {Ab4, 672}, {A4, 688}, {B4, 696}, {A4, 712}, {Db5, 720}, {A4, 736}, {NULL_SOUND, 752}, // Meto mewo awasete
    {A4, 768}, {A4, 784}, {Ab4, 800}, {A4, 816}, {B4, 824}, {A4, 840}, {Db5, 848}, {A4, 864}, {NULL_SOUND, 880}, // Yuukiwo wakeaou
    {A4, 896}, {A4, 912}, {Ab4, 928}, {A4, 944}, {B4, 952}, {A4, 968}, {Db5, 976}, {A4, 992}, {Gb4, 1008}, {A4, 1016}, // Kodouno rizumude
    {B4, 1024}, {A4, 1040}, {Db5, 1048}, {B4, 1064}, {A4, 1072}, {A4, 1080}, {NULL_SOUND, 1136}, // Rarara utaimashou
    {END_SOUND, 1152}
};

code chart_data_t angel_dream_climax_chart[] = {
    128, 144, 160, 176, 184, 200, 208, 224,
    256, 272, 288, 304, 312, 328, 336, 352,
    384, 400, 416, 432, 440, 456, 464, 480, 496, 504,
    512, 528, 536, 552, 560, 568,
    640, 656, 672, 688, 696, 712, 720, 736,
    768, 784, 800, 816, 824, 840, 848, 864,
    896, 912, 928, 944, 952, 968, 976, 992, 1008, 1016,
    1024, 1040, 1048, 1064, 1072, 1080,
    65535
};

code music_data_t angel_dream_climax_superslow[] = {
    {BPM_CHANGE_57, 0},
    {C5, 0}, {NULL_SOUND, 1}, {C5, 16}, {NULL_SOUND, 17}, {C5, 32}, {NULL_SOUND, 33}, {C5, 48}, {NULL_SOUND, 49},
    {A4, 128}, {A4, 144}, {Ab4, 160}, {A4, 176}, {B4, 184}, {A4, 200}, {Db5, 208}, {A4, 224}, {NULL_SOUND, 240}, // Teto tewo tsunaide
    {A4, 256}, {A4, 272}, {Ab4, 288}, {A4, 304}, {B4, 312}, {A4, 328}, {Db5, 336}, {A4, 352}, {NULL_SOUND, 368}, // Miraie tobidasou
    {A4, 384}, {A4, 400}, {Ab4, 416}, {A4, 432}, {B4, 440}, {A4, 456}, {Db5, 464}, {A4, 480}, {Gb4, 496}, {A4, 504}, // Onnaji yumeno iro
    {B4, 512}, {A4, 528}, {Db5, 536}, {B4, 552}, {A4, 560}, {A4, 568}, {NULL_SOUND, 624}, // Tadoritsukerukara
    {A4, 640}, {A4, 656}, {Ab4, 672}, {A4, 688}, {B4, 696}, {A4, 712}, {Db5, 720}, {A4, 736}, {NULL_SOUND, 752}, // Meto mewo awasete
    {A4, 768}, {A4, 784}, {Ab4, 800}, {A4, 816}, {B4, 824}, {A4, 840}, {Db5, 848}, {A4, 864}, {NULL_SOUND, 880}, // Yuukiwo wakeaou
    {A4, 896}, {A4, 912}, {Ab4, 928}, {A4, 944}, {B4, 952}, {A4, 968}, {Db5, 976}, {A4, 992}, {Gb4, 1008}, {A4, 1016}, // Kodouno rizumude
    {B4, 1024}, {A4, 1040}, {Db5, 1048}, {B4, 1064}, {A4, 1072}, {A4, 1080}, {NULL_SOUND, 1136}, // Rarara utaimashou
    {END_SOUND, 1152}
};

code music_data_t angel_dream_climax_slow[] = {
    {BPM_CHANGE_90, 0},
    {C5, 0}, {NULL_SOUND, 1}, {C5, 16}, {NULL_SOUND, 17}, {C5, 32}, {NULL_SOUND, 33}, {C5, 48}, {NULL_SOUND, 49},
    {A4, 128}, {A4, 144}, {Ab4, 160}, {A4, 176}, {B4, 184}, {A4, 200}, {Db5, 208}, {A4, 224}, {NULL_SOUND, 240}, // Teto tewo tsunaide
    {A4, 256}, {A4, 272}, {Ab4, 288}, {A4, 304}, {B4, 312}, {A4, 328}, {Db5, 336}, {A4, 352}, {NULL_SOUND, 368}, // Miraie tobidasou
    {A4, 384}, {A4, 400}, {Ab4, 416}, {A4, 432}, {B4, 440}, {A4, 456}, {Db5, 464}, {A4, 480}, {Gb4, 496}, {A4, 504}, // Onnaji yumeno iro
    {B4, 512}, {A4, 528}, {Db5, 536}, {B4, 552}, {A4, 560}, {A4, 568}, {NULL_SOUND, 624}, // Tadoritsukerukara
    {A4, 640}, {A4, 656}, {Ab4, 672}, {A4, 688}, {B4, 696}, {A4, 712}, {Db5, 720}, {A4, 736}, {NULL_SOUND, 752}, // Meto mewo awasete
    {A4, 768}, {A4, 784}, {Ab4, 800}, {A4, 816}, {B4, 824}, {A4, 840}, {Db5, 848}, {A4, 864}, {NULL_SOUND, 880}, // Yuukiwo wakeaou
    {A4, 896}, {A4, 912}, {Ab4, 928}, {A4, 944}, {B4, 952}, {A4, 968}, {Db5, 976}, {A4, 992}, {Gb4, 1008}, {A4, 1016}, // Kodouno rizumude
    {B4, 1024}, {A4, 1040}, {Db5, 1048}, {B4, 1064}, {A4, 1072}, {A4, 1080}, {NULL_SOUND, 1136}, // Rarara utaimashou
    {END_SOUND, 1152}
};

code music_data_t angel_dream_climax_fast[] = {
    {BPM_CHANGE_360, 0},
    {C5, 0}, {NULL_SOUND, 1}, {C5, 16}, {NULL_SOUND, 17}, {C5, 32}, {NULL_SOUND, 33}, {C5, 48}, {NULL_SOUND, 49},
    {A4, 128}, {A4, 144}, {Ab4, 160}, {A4, 176}, {B4, 184}, {A4, 200}, {Db5, 208}, {A4, 224}, {NULL_SOUND, 240}, // Teto tewo tsunaide
    {A4, 256}, {A4, 272}, {Ab4, 288}, {A4, 304}, {B4, 312}, {A4, 328}, {Db5, 336}, {A4, 352}, {NULL_SOUND, 368}, // Miraie tobidasou
    {A4, 384}, {A4, 400}, {Ab4, 416}, {A4, 432}, {B4, 440}, {A4, 456}, {Db5, 464}, {A4, 480}, {Gb4, 496}, {A4, 504}, // Onnaji yumeno iro
    {B4, 512}, {A4, 528}, {Db5, 536}, {B4, 552}, {A4, 560}, {A4, 568}, {NULL_SOUND, 624}, // Tadoritsukerukara
    {A4, 640}, {A4, 656}, {Ab4, 672}, {A4, 688}, {B4, 696}, {A4, 712}, {Db5, 720}, {A4, 736}, {NULL_SOUND, 752}, // Meto mewo awasete
    {A4, 768}, {A4, 784}, {Ab4, 800}, {A4, 816}, {B4, 824}, {A4, 840}, {Db5, 848}, {A4, 864}, {NULL_SOUND, 880}, // Yuukiwo wakeaou
    {A4, 896}, {A4, 912}, {Ab4, 928}, {A4, 944}, {B4, 952}, {A4, 968}, {Db5, 976}, {A4, 992}, {Gb4, 1008}, {A4, 1016}, // Kodouno rizumude
    {B4, 1024}, {A4, 1040}, {Db5, 1048}, {B4, 1064}, {A4, 1072}, {A4, 1080}, {NULL_SOUND, 1136}, // Rarara utaimashou
    {END_SOUND, 1152}
};

code music_data_t angel_dream_climax_superfast[] = {
    {BPM_CHANGE_720, 0},
    {C5, 0}, {NULL_SOUND, 1}, {C5, 16}, {NULL_SOUND, 17}, {C5, 32}, {NULL_SOUND, 33}, {C5, 48}, {NULL_SOUND, 49},
    {A4, 128}, {A4, 144}, {Ab4, 160}, {A4, 176}, {B4, 184}, {A4, 200}, {Db5, 208}, {A4, 224}, {NULL_SOUND, 240}, // Teto tewo tsunaide
    {A4, 256}, {A4, 272}, {Ab4, 288}, {A4, 304}, {B4, 312}, {A4, 328}, {Db5, 336}, {A4, 352}, {NULL_SOUND, 368}, // Miraie tobidasou
    {A4, 384}, {A4, 400}, {Ab4, 416}, {A4, 432}, {B4, 440}, {A4, 456}, {Db5, 464}, {A4, 480}, {Gb4, 496}, {A4, 504}, // Onnaji yumeno iro
    {B4, 512}, {A4, 528}, {Db5, 536}, {B4, 552}, {A4, 560}, {A4, 568}, {NULL_SOUND, 624}, // Tadoritsukerukara
    {A4, 640}, {A4, 656}, {Ab4, 672}, {A4, 688}, {B4, 696}, {A4, 712}, {Db5, 720}, {A4, 736}, {NULL_SOUND, 752}, // Meto mewo awasete
    {A4, 768}, {A4, 784}, {Ab4, 800}, {A4, 816}, {B4, 824}, {A4, 840}, {Db5, 848}, {A4, 864}, {NULL_SOUND, 880}, // Yuukiwo wakeaou
    {A4, 896}, {A4, 912}, {Ab4, 928}, {A4, 944}, {B4, 952}, {A4, 968}, {Db5, 976}, {A4, 992}, {Gb4, 1008}, {A4, 1016}, // Kodouno rizumude
    {B4, 1024}, {A4, 1040}, {Db5, 1048}, {B4, 1064}, {A4, 1072}, {A4, 1080}, {NULL_SOUND, 1136}, // Rarara utaimashou
    {END_SOUND, 1152}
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