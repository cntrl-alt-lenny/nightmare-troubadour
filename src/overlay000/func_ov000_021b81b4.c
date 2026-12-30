#include "game/memory_clear.h"
#include "game/ov000_story.h"

void func_ov000_021b81b4(void) {
    MI_CpuClear32(&gOv000_Screens, sizeof(gOv000_Screens));
}
