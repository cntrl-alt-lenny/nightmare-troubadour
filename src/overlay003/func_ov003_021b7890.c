#include "game/background_load.h"
#include "game/memory_clear.h"
#include <nitro/g2.h>
#include <nitro/gx_load.h>
#include "game/scene2d.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x6c];
    int unk6c;
} Unk021b7890;

extern u16 data_02060934[];
extern const char data_ov003_021b9ad4[];
extern void *func_02006d98(const char *name, int align);
extern void func_02006d70(void *arg0);

int func_ov003_021b7890(Unk021b7890 *self) {
    GraphicsLoadRequest load;
    void *file;

    REG_BG2CNT &= ~3;
    REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x404;
    REG_BG2OFS = 0;
    MI_CpuClearFast(G2_GetBG2ScrPtr(), 0x600);
    REG_BG3CNT &= ~3;
    REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x604;
    REG_BG3OFS = 0x1fc;
    MI_CpuClearFast(G2_GetBG3ScrPtr(), 0x600);
    GX_LoadBGPltt(data_02060934, 0x20, 0x20);
    GX_LoadBGPltt(data_02060934, 0x40, 0x20);
    if (self->unk6c) {
        file = func_02006d98(data_ov003_021b9ad4, 4);
        func_0201bafc(&load);
        load.file = file;
        load.layer = 2;
        load.map = -1;
        load.tileOffset = 0x44a0;
        load.paletteOffset = 0xa0;
        GraphicsLoad_Run(&load);
        func_02006d70(file);
    }
    return 1;
}
