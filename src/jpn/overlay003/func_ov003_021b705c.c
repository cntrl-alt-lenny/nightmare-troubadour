#include "../game/ov003_shared.h"
#include "../game/main_shared.h"
#include <nitro/mi.h>
#include "../game/scene2d.h"

typedef struct TextState TextState;

extern int data_ov003_021b7fd8[][6];
extern u16 data_0205fc08[];
extern TextState data_020924d0;
extern const char *data_ov003_021b7d7c[];
extern const char *data_ov003_021b7b98[];
extern const char *data_ov003_021b7e8c[];
extern const char *data_ov003_021b7d64[];
extern const char *data_ov003_021b7f2c[];
extern const char data_ov003_021b83e0[];

extern int Script_GetSharedValue(int index);
extern int func_0202010c(int index, int value);
extern void func_020484c8(const void *start, u32 size);
extern void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);
extern unsigned short *G2S_GetBG1ScrPtr(void);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern int sprintf(char *dst, const char *fmt, ...);
extern void *Vram_GetSubBg1TileBase(void);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);

int func_ov003_021b705c(Ov003_021bb3a8 *self) {
    int changedC = 0;
    int changed10 = 0;
    int changed14 = 0;
    int changed18 = 0;
    int changed1C = 0;
    int flags;
    u32 planes;
    char text[0x100];

    if (data_02093340.unk46 & 0x200) {
        self->unkC--;
        if (self->unkC < 0) {
            self->unkC = 42;
        }
        changedC = 1;
    } else if (data_02093340.unk46 & 0x100) {
        self->unkC++;
        if (self->unkC >= 43) {
            self->unkC = 0;
        }
        changedC = 1;
    } else if (data_02093340.unk46 & 0x800) {
        self->unk14--;
        if (self->unk14 < 0) {
            self->unk14 = 5;
        }
        changed14 = 1;
    } else if (data_02093340.unk46 & 1) {
        self->unk14++;
        if (self->unk14 >= 6) {
            self->unk14 = 0;
        }
        changed14 = 1;
    } else if (data_02093340.unk46 & 0x400) {
        self->unk10--;
        if (self->unk10 < 0) {
            self->unk10 = 3;
        }
        changed10 = 1;
    } else if (data_02093340.unk46 & 2) {
        self->unk10++;
        if (self->unk10 >= 4) {
            self->unk10 = 0;
        }
        changed10 = 1;
    } else if (data_02093340.unk46 & 0x40) {
        self->unk18--;
        if (self->unk18 < 0) {
            self->unk18 = 39;
        }
        changed18 = 1;
    } else if (data_02093340.unk46 & 0x80) {
        self->unk18++;
        if (self->unk18 >= 40) {
            self->unk18 = 0;
        }
        changed18 = 1;
    } else if (data_02093340.unk46 & 0x20) {
        self->unk1C--;
        if (self->unk1C < 0) {
            self->unk1C = 5;
        }
        changed1C = 1;
    } else if (data_02093340.unk46 & 0x10) {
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
    func_0202010c(0, flags);
    func_0202010c(2, data_ov003_021b7fd8[self->unkC][self->unk14]);
    func_0202010c(3, self->unk10);
    func_0202010c(4, self->unk18);
    func_0202010c(5, self->unk1C);

    REG_DB_BG1OFS = 0;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x2604;
    planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes | 2) << 8);
    func_020484c8(data_0205fc08, 0x20);
    GXS_LoadBGPltt(data_0205fc08, 0x1e0, 0x20);
    Text_WriteMap(&data_020924d0, G2S_GetBG1ScrPtr(), 0, 15);
    sprintf(text, data_ov003_021b83e0,
            self->unkC + 1, data_ov003_021b7f2c[self->unkC],
            self->unk14 + 1, data_ov003_021b7d7c[self->unk14],
            self->unk10 + 1, data_ov003_021b7b98[self->unk10],
            self->unk18 + 1, data_ov003_021b7e8c[self->unk18],
            self->unk1C + 1, data_ov003_021b7d64[self->unk1C]);
    MI_CpuClearFast(Vram_GetSubBg1TileBase(), 0x2400);
    Text_Draw(&data_020924d0, text, Vram_GetSubBg1TileBase(), 0, 0, 12);
    return 1;
}
