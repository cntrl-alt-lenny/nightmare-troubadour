#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x38];
    void (*unk38)(void);
    char pad3c[0xf0];
    u32 unk12c_0 : 10;
    u32 phase : 8;
    u32 unk12c_18 : 2;
    u32 waitsForKey : 1;
    u32 choice : 4;
    u32 unk12c_25 : 7;
    u32 unk130_0 : 8;
    u32 menuPhase : 8;
    u32 loaded : 1;
    u32 open : 1;
    u32 unk130_18 : 14;
} Story;

extern Story data_ov000_0225cf5c;
extern void func_ov000_021c0f74(void);
extern void *Layer_GetTiles(int layer);
extern u16 *Layer_GetMap(int layer);

int func_ov000_021c111c(void)
{
    Story *story = &data_ov000_0225cf5c;

    if (!story->loaded) {
        story->unk38();
    } else {
        func_ov000_021c0f74();
        MI_CpuClearFast(Layer_GetTiles(8), 0x20);
        MI_CpuClearFast(Layer_GetMap(8), 0x800);
    }
    story->loaded = 1;
    return 1;
}
