#include "game/memory_clear.h"

typedef struct {
    short unk0;
    short unk2;
    short unk4;
    short unk6;
} Rect;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    Rect unk14[9];
} ScrollBar;

extern ScrollBar data_ov003_021bb310;

int func_ov003_021b8ab4(ScrollBar *bar) {
    MI_CpuClear32(&data_ov003_021bb310, sizeof(ScrollBar));
    return 1;
}
