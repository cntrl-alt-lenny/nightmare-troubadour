#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct TextState TextState;

typedef struct {
    char pad0[0x46];
    u16 unk46;
} Unk02094c60;

typedef struct {
    char pad0[0xc];
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
} Unk021b92a8;

extern Unk02094c60 data_02094c60;
extern int data_ov003_021ba258[][6];
extern u16 data_02060934[];
extern TextState data_02093df0;
extern const char *data_ov003_021b9ffc[];
extern const char *data_ov003_021b9e18[];
extern const char *data_ov003_021ba10c[];
extern const char *data_ov003_021b9fe4[];
extern const char *data_ov003_021ba1ac[];
extern const char data_ov003_021ba660[];

extern int Script_GetSharedValue(int index);
extern int func_020202fc(int index, int value);
extern void DC_FlushRange(const void *start, u32 size);
extern void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);
extern unsigned short *G2S_GetBG1ScrPtr(void);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern int sprintf(char *dst, const char *fmt, ...);
extern void *Vram_GetSubBg1TileBase(void);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);

int func_ov003_021b92a8(Unk021b92a8 *self) {
    int changedC = 0;
    int changed10 = 0;
    int changed14 = 0;
    int changed18 = 0;
    int changed1C = 0;
    int flags;
    u32 planes;
    char text[0x100];

    if (data_02094c60.unk46 & 0x200) {
        self->unkC--;
        if (self->unkC < 0) {
            self->unkC = 42;
        }
        changedC = 1;
    } else if (data_02094c60.unk46 & 0x100) {
        self->unkC++;
        if (self->unkC >= 43) {
            self->unkC = 0;
        }
        changedC = 1;
    } else if (data_02094c60.unk46 & 0x800) {
        self->unk14--;
        if (self->unk14 < 0) {
            self->unk14 = 5;
        }
        changed14 = 1;
    } else if (data_02094c60.unk46 & 1) {
        self->unk14++;
        if (self->unk14 >= 6) {
            self->unk14 = 0;
        }
        changed14 = 1;
    } else if (data_02094c60.unk46 & 0x400) {
        self->unk10--;
        if (self->unk10 < 0) {
            self->unk10 = 3;
        }
        changed10 = 1;
    } else if (data_02094c60.unk46 & 2) {
        self->unk10++;
        if (self->unk10 >= 4) {
            self->unk10 = 0;
        }
        changed10 = 1;
    } else if (data_02094c60.unk46 & 0x40) {
        self->unk18--;
        if (self->unk18 < 0) {
            self->unk18 = 39;
        }
        changed18 = 1;
    } else if (data_02094c60.unk46 & 0x80) {
        self->unk18++;
        if (self->unk18 >= 40) {
            self->unk18 = 0;
        }
        changed18 = 1;
    } else if (data_02094c60.unk46 & 0x20) {
        self->unk1C--;
        if (self->unk1C < 0) {
            self->unk1C = 5;
        }
        changed1C = 1;
    } else if (data_02094c60.unk46 & 0x10) {
        self->unk1C++;
        if (self->unk1C >= 6) {
            self->unk1C = 0;
        }
        changed1C = 1;
    }

    flags = Script_GetSharedValue(0);
    if (changedC || changed14) {
        flags |= 1;
    }
    if (changed10) {
        flags |= 2;
    }
    if (changed18) {
        flags |= 4;
    }
    if (changed1C) {
        flags |= 8;
    }
    func_020202fc(0, flags);
    func_020202fc(2, data_ov003_021ba258[self->unkC][self->unk14]);
    func_020202fc(3, self->unk10);
    func_020202fc(4, self->unk18);
    func_020202fc(5, self->unk1C);

    *(volatile u32 *)0x04001014 = 0;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & 0x43) | 0x2604;
    planes = (*(volatile u32 *)0x04001000 & 0x1f00) >> 8;
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | ((planes | 2) << 8);
    DC_FlushRange(data_02060934, 0x20);
    GXS_LoadBGPltt(data_02060934, 0x1e0, 0x20);
    Text_WriteMap(&data_02093df0, G2S_GetBG1ScrPtr(), 0, 15);
    sprintf(text, data_ov003_021ba660,
            self->unkC + 1, data_ov003_021ba1ac[self->unkC],
            self->unk14 + 1, data_ov003_021b9ffc[self->unk14],
            self->unk10 + 1, data_ov003_021b9e18[self->unk10],
            self->unk18 + 1, data_ov003_021ba10c[self->unk18],
            self->unk1C + 1, data_ov003_021b9fe4[self->unk1C]);
    MI_CpuClearFast(Vram_GetSubBg1TileBase(), 0x2400);
    Text_Draw(&data_02093df0, text, Vram_GetSubBg1TileBase(), 0, 0, 12);
    return 1;
}
