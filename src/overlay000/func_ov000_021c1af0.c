#include "game/memory_clear.h"
#include "game/ov000_story.h"

void func_ov000_021c1af0(Portrait *portrait) {
    MI_CpuClear32(portrait, sizeof(Portrait));
    portrait->shown = 1;
    portrait->blinking = 1;
    portrait->order = 17;
}
