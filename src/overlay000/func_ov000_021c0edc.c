#include "game/memory_clear.h"

typedef unsigned int u32;
typedef struct {
    char pad0[0x34];
    void (*unk34)(int arg0);
    int (*unk38)(void);
    char pad3c[0xe8];
    int unk124;
    int unk128;
    u32 unk12c;
    u32 unk130;
} Story;

extern Story data_ov000_0225cf5c;
extern void *Layer_GetTiles(int layer);

void func_ov000_021c0edc(void) {
    Story *story = &data_ov000_0225cf5c;
    int tiles = data_ov000_0225cf5c.unk124 ? story->unk124 : 0x4a0;

    MI_CpuClearFast((void *)(tiles + (int)Layer_GetTiles(8)), 0x1500);
}
