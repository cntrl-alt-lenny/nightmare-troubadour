#include "game/memory_clear.h"
#include "game/ov000_story.h"

typedef struct {
    char pad0[0x28];
    unsigned int unk28_0 : 3;
    unsigned int unk28_3 : 3;
    unsigned int unk28_6 : 5;
} Ov000Screen;

extern Screens gOv000_Screens;

void func_ov000_021b81b4(void) {
    MI_CpuClear32(&gOv000_Screens, sizeof(gOv000_Screens));
}
