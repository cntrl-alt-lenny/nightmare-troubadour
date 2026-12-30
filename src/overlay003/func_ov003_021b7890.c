#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct GraphicsLoadRequest {
    void *file;
    int unk4;
    int map;
    int tileOffset;
    short paletteOffset;
    unsigned short spriteCount;
    unsigned short layer : 4;
    unsigned short unk14_4 : 1;
    unsigned short unk14_5 : 11;
    unsigned short unk16;
    unsigned int unk18_0 : 14;
    unsigned int unk18_14 : 3;
    unsigned int unk18_17 : 15;
    int unk1c;
    int unk20;
} GraphicsLoadRequest;

typedef struct {
    char pad0[0x6c];
    int unk6c;
} Unk021b7890;

extern u16 data_02060934[];
extern const char data_ov003_021b9ad4[];
extern void *G2_GetBG2ScrPtr(void);
extern void *G2_GetBG3ScrPtr(void);
extern void GX_LoadBGPltt(void *src, int offset, unsigned int size);
extern void *func_02006d98(const char *name, int align);
extern int func_0201bafc(void *dest);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);

int func_ov003_021b7890(Unk021b7890 *self) {
    GraphicsLoadRequest load;
    void *file;

    *(volatile u16 *)0x400000c &= ~3;
    *(volatile u16 *)0x400000c = (*(volatile u16 *)0x400000c & 0x43) | 0x404;
    *(volatile u32 *)0x4000018 = 0;
    MI_CpuClearFast(G2_GetBG2ScrPtr(), 0x600);
    *(volatile u16 *)0x400000e &= ~3;
    *(volatile u16 *)0x400000e = (*(volatile u16 *)0x400000e & 0x43) | 0x604;
    *(volatile u32 *)0x400001c = 0x1fc;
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
