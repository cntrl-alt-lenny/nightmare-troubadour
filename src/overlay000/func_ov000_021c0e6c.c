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
typedef unsigned short u16;
extern u16 *Layer_GetMap(int layer);
extern void *Layer_GetTiles(int layer);

void func_ov000_021c0e6c(void) {
    Story *story = &data_ov000_0225cf5c;
    int offset = data_ov000_0225cf5c.unk128 ? story->unk128 + 0x840 : 0x20;

    MI_CpuClearFast(Layer_GetMap(3), 0x800);
    MI_CpuClearFast((void *)(offset + (int)Layer_GetTiles(3)), 0x1640);
}
