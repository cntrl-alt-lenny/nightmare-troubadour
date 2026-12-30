#include <nitro/mi.h>
#include "../game/ov000_story.h"

void func_ov000_021bfa5c(Portrait *portrait) {
    MI_CpuClear32(portrait, sizeof(Portrait));
    portrait->shown = 1;
    portrait->blinking = 1;
    portrait->order = 17;
}
