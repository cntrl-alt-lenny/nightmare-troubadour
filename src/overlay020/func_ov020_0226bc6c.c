#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct GraphicsLoadRequest {
    void *file;
    int unk4;
    int map;
    int tileOffset;
    short paletteOffset;
    u16 spriteCount;
    u16 layer : 4;
    u16 unk14_4 : 1;
    u16 unk14_5 : 11;
    u16 unk16;
    u32 unk18_0 : 14;
    u32 unk18_14 : 3;
    u32 unk18_17 : 15;
    int unk1c;
    int unk20;
} GraphicsLoadRequest;

extern void *func_02006d98(const char *name, int align);
extern int func_0201bafc(void *dest);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);

extern const char data_ov020_0227f23c[];
extern const char data_ov020_0227f254[];
extern const char data_ov020_0227f26c[];
extern u16 data_02060934[];
extern unsigned short *G2S_GetBG0ScrPtr(void);
extern void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);

void func_ov020_0226bc6c(void *unused0) {
    GraphicsLoadRequest first, second, third;
    void *file;
    u32 planes;
    u32 window;

    *(volatile u32 *)0x04001010 = 0;
    *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & ~3) | 3;
    *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & 0x43) | 4;
    MI_CpuClearFast(G2S_GetBG0ScrPtr(), 0x800);

    window = (*(volatile u16 *)0x04001048 & ~0x3f) | 0xb;
    *(volatile u16 *)0x04001048 = window | 0x20;
    window = (*(volatile u16 *)0x0400104a & ~0x3f) | 0x1f;
    *(volatile u16 *)0x0400104a = window | 0x20;
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0xe000) | 0x2000;
    *(volatile u16 *)0x04001040 = 0xff;
    *(volatile u16 *)0x04001044 = 0xb0c0;
    planes = (*(volatile u32 *)0x04001000 & 0x1f00) >> 8;
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | ((planes | 1) << 8);

    file = func_02006d98(data_ov020_0227f23c, 4);
    func_0201bafc(&first);
    first.layer = 5;
    first.map = -1;
    first.tileOffset = 0x40;
    first.paletteOffset = 0xa0;
    first.file = file;
    GraphicsLoad_Run(&first);
    func_02006d70(file);

    file = func_02006d98(data_ov020_0227f254, 4);
    func_0201bafc(&second);
    second.layer = 5;
    second.map = -1;
    second.tileOffset = -1;
    second.paletteOffset = 0xc0;
    second.file = file;
    GraphicsLoad_Run(&second);
    func_02006d70(file);

    file = func_02006d98(data_ov020_0227f26c, 4);
    func_0201bafc(&third);
    third.layer = 5;
    third.map = -1;
    third.tileOffset = 0x1e0;
    third.paletteOffset = 0x120;
    third.file = file;
    GraphicsLoad_Run(&third);
    func_02006d70(file);

    GXS_LoadBGPltt(data_02060934, 0, 0x20);
}
