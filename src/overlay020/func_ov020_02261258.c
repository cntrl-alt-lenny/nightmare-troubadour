#include "game/memory_clear.h"

typedef unsigned int u32;
typedef unsigned short u16;

typedef struct GraphicsLoadRequest {
    void *file;
    int unk4;
    void *map;
    int tileOffset;
    short paletteOffset;
    unsigned short spriteCount;
    unsigned short layer : 4;
    unsigned short useExtendedPalette : 1;
    unsigned short unk14_5 : 11;
    unsigned short unk16;
    unsigned int unk18_0 : 14;
    unsigned int extendedSlot : 3;
    unsigned int unk18_17 : 15;
    int unk1c;
    int unk20;
} GraphicsLoadRequest;

typedef struct {
    unsigned short tiles[32];
} ScreenRow;
typedef struct DialogButton {
    int active;
    int unk4;
    int label;
    int x;
    int y;
    int tiles;
    int unk18;
    int unk1c;
} DialogButton;

typedef struct {
    int unk0, mode;
    u32 unk8;
    int unkc, unk10, unk14, unk18, unk1c;
    int unk20, unk24, row, height;
    int unk30, unk34, unk38, unk3c, unk40, unk44;
    char pad48[0x3c];
    ScreenRow frameRows[4];
    int buttonCount;
    DialogButton buttons[3];
    char pad1e8[0x10];
    int unk1f8, unk1fc;
    char pad200[0xc];
    char unk20c;
    char pad20d[0x17];
    int unk224;
} Ov020Dialog;

typedef Ov020Dialog Dialog;
typedef Ov020Dialog Ov020Results;
typedef struct { int step; u32 unk4; char pad8[0xa0]; int unka8, unkac; } Unk_02282ac8;
typedef struct { char pad0[0x9c4]; int unk9c4, unk9c8; } Unk_0228204c;
typedef struct { char pad0[0x1e4]; int unk1e4; char pad1e8[4]; } Ov020DuelInfo;
typedef struct Ov020ActionMenu Ov020ActionMenu;
typedef Ov020ActionMenu Unk_022834ac;

extern Unk_02282ac8 data_ov020_02282ac8;
extern Unk_0228204c data_ov020_0228204c;
extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_022834ac data_ov020_022834ac;
extern int data_ov020_02282a04;
extern const char data_ov020_0227ebf0[];
extern void GXS_SetGraphicsMode(unsigned int v);
extern void *G2S_GetBG2CharPtr(void);
extern void *G2S_GetBG2ScrPtr(void);
extern void *G2S_GetBG3ScrPtr(void);
extern void func_ov020_0226023c(Dialog *dialog, char *text);
extern void func_ov020_022620d4(void *dialog);
extern void func_ov020_02261088(Ov020Dialog *dialog, int rows);
extern void func_ov020_022629ec(DialogButton *button, int x, int y, int label, int tiles, int value);
extern void func_ov020_02260edc(Ov020Dialog *self);
extern int func_0201bafc(void *dest);
extern void *func_02006d98(const char *name, int align);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern void func_ov020_02260d58(Ov020Dialog *self);
extern void func_ov020_0225f06c(Ov020Dialog *dialog, int index);
extern void func_ov020_02260bfc(Ov020Dialog *self);
extern void func_ov020_02260b1c(void *self);
extern int func_ov020_021b9e2c(void);
extern int func_ov020_02260a1c(Dialog *dialog);
extern void func_ov020_022608cc(Ov020Dialog *self, int lines);
extern void func_ov020_02261d1c(Ov020Results *results);
extern int func_ov020_0225ec08(Dialog *dialog);
extern void func_ov020_0226a980(Ov020ActionMenu *menu, int active);

void func_ov020_02261258(Ov020Dialog *d, int mode, char *text, u32 arg)
{
    int i, lines;
    int *selection;
    u32 mask;
    GraphicsLoadRequest load;
    u32 windows;

    d->unk0 = 1;
    d->mode = mode;
    d->unk8 = arg;
    d->unkc = 0;
    d->unk30 = 0;
    d->unk38 = 0;
    d->unk34 = 0;
    d->unk1c = 0;
    d->unk10 = -1;
    d->unk20 = 0;
    d->unk24 = 0;
    d->unk3c = 0;
    d->unk40 = 0;
    d->unk44 = 0;
    d->unk1f8 = 0;
    d->unk1fc = -1;
    d->unk20c = 0;
    d->unk224 = 0;
    data_ov020_02282ac8.unkac = data_ov020_02282ac8.unkac < 16 ? 16 : data_ov020_02282ac8.unkac;
    GXS_SetGraphicsMode(0);
    *(volatile u32 *)0x4001018 = 0;
    *(volatile u16 *)0x400100c &= ~3;
    if (d->mode < 0 || d->mode == 11)
        *(volatile u16 *)0x400100c = (*(volatile u16 *)0x400100c & 0x43) | 0x210;
    else
        *(volatile u16 *)0x400100c = (*(volatile u16 *)0x400100c & 0x43) | 0x290;
    MI_CpuClearFast(G2S_GetBG2CharPtr(), 0x40);
    MI_CpuClearFast(G2S_GetBG2ScrPtr(), 0x800);
    *(volatile u32 *)0x400101c = 0;
    *(volatile u16 *)0x400100e &= ~3;
    *(volatile u16 *)0x400100e = (*(volatile u16 *)0x400100e & 0x43) | 0x490;
    MI_CpuClearFast(G2S_GetBG3ScrPtr(), 0x800);
    func_ov020_0226023c((Dialog *)d, text);
    func_ov020_022620d4(d);
    d->buttonCount = 0;
    d->unk18 = -1;
    switch (d->mode) {
    case 0:
    case 13:
        func_ov020_02261088(d, d->row + 5);
        func_ov020_022629ec(&d->buttons[0], 13, d->row, 0, 0xa040, 1);
        d->buttonCount = 1;
        d->unk10 = 0;
        break;
    case 1:
    case 2:
        func_ov020_02261088(d, d->row + 5);
        func_ov020_022629ec(&d->buttons[0], 9, d->row, 2 + (d->mode == 2), 0xa040, 1);
        func_ov020_022629ec(&d->buttons[1], 17, d->row, 4 + (d->mode == 2), 0xac40, 0);
        d->buttonCount = 2;
        d->unk10 = 0;
        d->unk18 = 1;
        break;
    case 8:
        func_ov020_02261088(d, d->row + 5);
        func_ov020_022629ec(&d->buttons[0], 9, d->row, 7, 0xa040, 0);
        func_ov020_022629ec(&d->buttons[1], 17, d->row, 8, 0xac40, 1);
        d->buttonCount = 2;
        d->unk10 = 0;
        break;
    case 7:
        func_ov020_02261088(d, d->row + 5);
        func_ov020_022629ec(&d->buttons[0], 9, d->row, 6, 0xa040, 0);
        func_ov020_022629ec(&d->buttons[1], 17, d->row, 6, 0xac40, 1);
        d->buttonCount = 2;
        d->unk10 = 0;
        d->unkc = (u16)d->unk8;
        break;
    case 4:
        func_ov020_02261088(d, d->row + 5);
        func_ov020_02260edc(d);
        selection = &data_ov020_02282a04;
        for (i = 0; i < 7; i++) {
            if ((d->unk8 >> i) & 1) {
                func_ov020_022629ec(&d->buttons[d->buttonCount], 4 + i * 4, d->row, 14, 0, i);
                if (i == *selection) {
                    d->unk18 = d->buttonCount;
                    d->unk10 = d->unk18;
                }
                d->buttonCount++;
            }
        }
        break;
    case 12:
        func_0201bafc(&load);
        load.file = func_02006d98(data_ov020_0227ebf0, 4);
        load.map = (void *)-1;
        load.layer = 7;
        load.tileOffset = 0xa040;
        load.extendedSlot = 7;
        load.paletteOffset = 0x400;
        load.useExtendedPalette = 1;
        GraphicsLoad_Run(&load);
        func_02006d70(load.file);
        func_ov020_02261088(d, d->row + 4);
        break;
    case 32:
        func_ov020_02261088(d, d->row + 1);
        break;
    case 5:
        d->unk20 = 20;
        func_ov020_02261088(d, d->row + 11);
        func_ov020_02260d58(d);
        func_ov020_0225f06c(d, 0);
        func_ov020_022629ec(&d->buttons[0], 6, d->row + 6, 15, 0xa040, 0);
        func_ov020_022629ec(&d->buttons[1], 13, d->row + 6, 0, 0xac40, 0);
        func_ov020_022629ec(&d->buttons[2], 22, d->row + 6, 16, 0xb840, 0);
        d->buttonCount = 3;
        d->unk10 = 1;
        d->unk34 = 1;
        break;
    case 6:
        d->unk20 = 6;
        func_ov020_02261088(d, d->row + 9);
        func_ov020_02260bfc(d);
        func_ov020_0225f06c(d, 0);
        func_ov020_022629ec(&d->buttons[0], 6, d->row + 4, 15, 0xa040, 0);
        func_ov020_022629ec(&d->buttons[1], 13, d->row + 4, 0, 0xac40, 0);
        func_ov020_022629ec(&d->buttons[2], 22, d->row + 4, 16, 0xb840, 0);
        d->buttonCount = 3;
        d->unk10 = 1;
        d->unk34 = 1;
        break;
    case 9:
        d->unk20 = 6;
        func_ov020_02261088(d, d->row + 8);
        func_ov020_02260b1c(d);
        func_ov020_022629ec(&d->buttons[0], 6, d->row + 3, 15, 0xa040, 0);
        func_ov020_022629ec(&d->buttons[1], 13, d->row + 3, 0, 0xac40, 0);
        func_ov020_022629ec(&d->buttons[2], 22, d->row + 3, 16, 0xb840, 0);
        d->buttonCount = 3;
        d->unk10 = 1;
        d->unk34 = 1;
        break;
    case 10:
        d->unk20 = (u16)(d->unk8 >> 16);
        func_ov020_02261088(d, d->row + 8);
        func_ov020_0225f06c(d, 0);
        func_ov020_022629ec(&d->buttons[0], 6, d->row + 3, 15, 0xa040, 0);
        func_ov020_022629ec(&d->buttons[1], 13, d->row + 3, 0, 0xac40, 0);
        func_ov020_022629ec(&d->buttons[2], 22, d->row + 3, 16, 0xb840, 0);
        d->buttonCount = 3;
        d->unk10 = 1;
        d->unk34 = 1;
        break;
    case 3:
        d->unk20 = func_ov020_021b9e2c();
        lines = func_ov020_02260a1c((Dialog *)d);
        func_ov020_02261088(d, d->row + 9 + lines);
        func_ov020_022608cc(d, lines);
        func_ov020_0225f06c(d, 0);
        func_ov020_022629ec(&d->buttons[0], 6, d->row + 4 + lines, 15, 0xa040, 0);
        func_ov020_022629ec(&d->buttons[1], 13, d->row + 4 + lines, 0, 0xac40, 0);
        func_ov020_022629ec(&d->buttons[2], 22, d->row + 4 + lines, 16, 0xb840, 0);
        d->buttonCount = 3;
        d->unk10 = 1;
        d->unk34 = 1;
        break;
    case 11:
        if (data_ov020_0228204c.unk9c4 && gOv020_DuelInfo.unk1e4 != 1) {
            d->unk0 = 0;
            return;
        }
        mask = *(volatile u16 *)0x4001048 & ~0x3f00;
        mask |= 0x1f00;
        mask = (int)mask | 0x2000;
        *(volatile u16 *)0x4001048 = mask;
        mask = *(volatile u16 *)0x400104a & ~0x3f;
        mask |= 0x1b;
        mask = (int)mask | 0x20;
        *(volatile u16 *)0x400104a = mask;
        *(volatile u16 *)0x4001042 = 0x19e7;
        *(volatile u16 *)0x4001046 = 0x157c;
        windows = (*(volatile u32 *)0x4001000 & 0xe000) >> 13;
        *(volatile u32 *)0x4001000 = (*(volatile u32 *)0x4001000 & ~0xe000) | ((windows | 2) << 13);
        func_ov020_02261088(d, 0);
        func_ov020_02261d1c((Ov020Results *)d);
        MI_CpuClearFast(d->frameRows, 0x100);
        func_ov020_022629ec(&d->buttons[0], 13, 20, 9, 0xd040, 1);
        d->buttonCount = 1;
        d->unk10 = 0;
        d->unk8 = 0;
        break;
    }
    if (func_ov020_0225ec08((Dialog *)d)) {
        func_ov020_0226a980(&data_ov020_022834ac, 1);
        data_ov020_02282ac8.unka8 = 2;
    }
}
