#include "game/scene2d.h"
#include "game/background_load.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_dialog.h"
#include "nitro/g2.h"
#include "game/ov020_shared.h"
#include "game/memory_clear.h"
#include "game/ov020_turn_view.h"

#ifndef REG_DB_WIN1H
#define REG_DB_WIN1H (*(volatile u16 *)0x04001042)
#define REG_DB_WIN1V (*(volatile u16 *)0x04001046)
#endif

typedef struct {
    unsigned short tiles[32];
} ScreenRow;
typedef Ov020Dialog Ov020Results;

extern int data_ov020_02282a04;
extern const char data_ov020_0227ebf0[];
extern void GXS_SetGraphicsMode(unsigned int v);
extern void *G2S_GetBG2CharPtr(void);
extern void func_ov020_0226023c(Ov020Dialog *dialog, char *text);
extern void func_ov020_022620d4(void *dialog);
extern void func_ov020_02261088(Ov020Dialog *dialog, int rows);
extern void func_ov020_022629ec(Ov020DialogButton *button, int x, int y, int label, int tiles, int value);
extern void func_ov020_02260edc(Ov020Dialog *self);
extern void *func_02006d98(const char *name, int align);
extern void func_02006d70(void *arg0);
extern void func_ov020_02260d58(Ov020Dialog *self);
extern void func_ov020_0225f06c(Ov020Dialog *dialog, int index);
extern void func_ov020_02260bfc(Ov020Dialog *self);
extern void func_ov020_02260b1c(void *self);
extern int func_ov020_021b9e2c(void);
extern int func_ov020_02260a1c(Ov020Dialog *dialog);
extern void func_ov020_022608cc(Ov020Dialog *self, int lines);
extern void func_ov020_02261d1c(Ov020Results *results);
extern int func_ov020_0225ec08(Ov020Dialog *dialog);
extern void func_ov020_0226a980(Ov020_022834ac *menu, int active);

void func_ov020_02261258(Ov020Dialog *d, int mode, char *text, u32 arg)
{
    int i, lines;
    int *selection;
    u32 mask;
    GraphicsLoadRequest load;
    u32 windows;

    d->active = 1;
    d->mode = mode;
    d->unk8 = arg;
    d->unkC = 0;
    d->fade = 0;
    d->unk38 = 0;
    d->unk34 = 0;
    d->index = 0;
    d->selection = -1;
    d->count = 0;
    d->unk24 = 0;
    d->total = 0;
    d->unk40 = 0;
    d->unk44 = 0;
    d->slider.pressed = 0;
    d->slider.dragPart = -1;
    d->slider.shown = 0;
    d->slider.top = 0;
    data_ov020_02282ac8.unkAC = data_ov020_02282ac8.unkAC < 16 ? 16 : data_ov020_02282ac8.unkAC;
    GXS_SetGraphicsMode(0);
    REG_DB_BG2OFS = 0;
    REG_DB_BG2CNT &= ~3;
    if (d->mode < 0 || d->mode == 11)
        REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x210;
    else
        REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x290;
    MI_CpuClearFast(G2S_GetBG2CharPtr(), 0x40);
    MI_CpuClearFast(G2S_GetBG2ScrPtr(), 0x800);
    REG_DB_BG3OFS = 0;
    REG_DB_BG3CNT &= ~3;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x490;
    MI_CpuClearFast(G2S_GetBG3ScrPtr(), 0x800);
    func_ov020_0226023c((Ov020Dialog *)d, text);
    func_ov020_022620d4(d);
    d->options = 0;
    d->cancel = -1;
    switch (d->mode) {
    case 0:
    case 13:
        func_ov020_02261088(d, d->row + 5);
        func_ov020_022629ec(&d->buttons[0], 13, d->row, 0, 0xa040, 1);
        d->options = 1;
        d->selection = 0;
        break;
    case 1:
    case 2:
        func_ov020_02261088(d, d->row + 5);
        func_ov020_022629ec(&d->buttons[0], 9, d->row, 2 + (d->mode == 2), 0xa040, 1);
        func_ov020_022629ec(&d->buttons[1], 17, d->row, 4 + (d->mode == 2), 0xac40, 0);
        d->options = 2;
        d->selection = 0;
        d->cancel = 1;
        break;
    case 8:
        func_ov020_02261088(d, d->row + 5);
        func_ov020_022629ec(&d->buttons[0], 9, d->row, 7, 0xa040, 0);
        func_ov020_022629ec(&d->buttons[1], 17, d->row, 8, 0xac40, 1);
        d->options = 2;
        d->selection = 0;
        break;
    case 7:
        func_ov020_02261088(d, d->row + 5);
        func_ov020_022629ec(&d->buttons[0], 9, d->row, 6, 0xa040, 0);
        func_ov020_022629ec(&d->buttons[1], 17, d->row, 6, 0xac40, 1);
        d->options = 2;
        d->selection = 0;
        d->unkC = (u16)d->unk8;
        break;
    case 4:
        func_ov020_02261088(d, d->row + 5);
        func_ov020_02260edc(d);
        selection = &data_ov020_02282a04;
        for (i = 0; i < 7; i++) {
            if ((d->unk8 >> i) & 1) {
                func_ov020_022629ec(&d->buttons[d->options], 4 + i * 4, d->row, 14, 0, i);
                if (i == *selection) {
                    d->cancel = d->options;
                    d->selection = d->cancel;
                }
                d->options++;
            }
        }
        break;
    case 12:
        func_0201bafc(&load);
        load.file = func_02006d98(data_ov020_0227ebf0, 4);
        load.map = -1;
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
        d->count = 20;
        func_ov020_02261088(d, d->row + 11);
        func_ov020_02260d58(d);
        func_ov020_0225f06c(d, 0);
        func_ov020_022629ec(&d->buttons[0], 6, d->row + 6, 15, 0xa040, 0);
        func_ov020_022629ec(&d->buttons[1], 13, d->row + 6, 0, 0xac40, 0);
        func_ov020_022629ec(&d->buttons[2], 22, d->row + 6, 16, 0xb840, 0);
        d->options = 3;
        d->selection = 1;
        d->unk34 = 1;
        break;
    case 6:
        d->count = 6;
        func_ov020_02261088(d, d->row + 9);
        func_ov020_02260bfc(d);
        func_ov020_0225f06c(d, 0);
        func_ov020_022629ec(&d->buttons[0], 6, d->row + 4, 15, 0xa040, 0);
        func_ov020_022629ec(&d->buttons[1], 13, d->row + 4, 0, 0xac40, 0);
        func_ov020_022629ec(&d->buttons[2], 22, d->row + 4, 16, 0xb840, 0);
        d->options = 3;
        d->selection = 1;
        d->unk34 = 1;
        break;
    case 9:
        d->count = 6;
        func_ov020_02261088(d, d->row + 8);
        func_ov020_02260b1c(d);
        func_ov020_022629ec(&d->buttons[0], 6, d->row + 3, 15, 0xa040, 0);
        func_ov020_022629ec(&d->buttons[1], 13, d->row + 3, 0, 0xac40, 0);
        func_ov020_022629ec(&d->buttons[2], 22, d->row + 3, 16, 0xb840, 0);
        d->options = 3;
        d->selection = 1;
        d->unk34 = 1;
        break;
    case 10:
        d->count = (u16)(d->unk8 >> 16);
        func_ov020_02261088(d, d->row + 8);
        func_ov020_0225f06c(d, 0);
        func_ov020_022629ec(&d->buttons[0], 6, d->row + 3, 15, 0xa040, 0);
        func_ov020_022629ec(&d->buttons[1], 13, d->row + 3, 0, 0xac40, 0);
        func_ov020_022629ec(&d->buttons[2], 22, d->row + 3, 16, 0xb840, 0);
        d->options = 3;
        d->selection = 1;
        d->unk34 = 1;
        break;
    case 3:
        d->count = func_ov020_021b9e2c();
        lines = func_ov020_02260a1c((Ov020Dialog *)d);
        func_ov020_02261088(d, d->row + 9 + lines);
        func_ov020_022608cc(d, lines);
        func_ov020_0225f06c(d, 0);
        func_ov020_022629ec(&d->buttons[0], 6, d->row + 4 + lines, 15, 0xa040, 0);
        func_ov020_022629ec(&d->buttons[1], 13, d->row + 4 + lines, 0, 0xac40, 0);
        func_ov020_022629ec(&d->buttons[2], 22, d->row + 4 + lines, 16, 0xb840, 0);
        d->options = 3;
        d->selection = 1;
        d->unk34 = 1;
        break;
    case 11:
        if (data_ov020_0228204c.puzzle && gOv020_DuelInfo.winner != 1) {
            d->active = 0;
            return;
        }
        mask = REG_DB_WININ & ~0x3f00;
        mask |= 0x1f00;
        /* The signed operations keep the window effects bits separate from the plane bits. */
        mask = (int)mask | 0x2000;
        REG_DB_WININ = mask;
        mask = REG_DB_WINOUT & ~0x3f;
        mask |= 0x1b;
        mask = (int)mask | 0x20;
        REG_DB_WINOUT = mask;
        REG_DB_WIN1H = 0x19e7;
        REG_DB_WIN1V = 0x157c;
        windows = (REG_DB_DISPCNT & 0xe000) >> 13;
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0xe000) | ((windows | 2) << 13);
        func_ov020_02261088(d, 0);
        func_ov020_02261d1c((Ov020Results *)d);
        MI_CpuClearFast(d->frameRows, 0x100);
        func_ov020_022629ec(&d->buttons[0], 13, 20, 9, 0xd040, 1);
        d->options = 1;
        d->selection = 0;
        d->unk8 = 0;
        break;
    }
    if (func_ov020_0225ec08((Ov020Dialog *)d)) {
        func_ov020_0226a980(&data_ov020_022834ac, 1);
        data_ov020_02282ac8.unkA8 = 2;
    }
}
