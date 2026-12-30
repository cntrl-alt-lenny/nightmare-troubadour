#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

#define REG_DISPCNT (*(volatile u32 *)0x04000000)

typedef struct Script Script;

typedef struct {
    char path[0x20];
    int unk20;
    int unk24;
} Ov020Picture;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 unk0_6 : 10;
} Ov020BoardLocation;

typedef struct {
    Script *unk0;
    Script *unk4;
    int unk8;
    int unkc;
    int unk10;
    Ov020Picture unk14[46];
    Ov020Picture unk744[10];
    Ov020Picture unk8d4[2];
    Ov020Picture unk924[6];
    Ov020Picture unka14[2];
    char unka64[10][0x20];
    int unkba4;
    int unkba8;
    int unkbac;
    char padbb0[4];
    int unkbb4;
    int unkbb8;
    int mode;
    int unkbc0;
    int unkbc4;
    int unkbc8;
    int unkbcc;
    char padbd0[8];
    Ov020BoardLocation unkbd8;
    Ov020BoardLocation unkbda[2];
    Ov020BoardLocation unkbde[2];
    char padbe2[0x26];
    int unkc08;
    int unkc0c;
    int unkc10;
    int unkc14[3];
    int unkc20;
    char padc24[0x34];
    int unkc58;
    char padc5c[0x44];
} Unk_022835d4;

typedef struct {
    char pad0[0xb6c];
    int unkb6c;
} Struct_02094160;

typedef struct {
    int unk0;
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
    u32 unk4_4 : 28;
} Struct_02096fa8;

extern Unk_022835d4 data_ov020_022835d4;
extern char data_02077f10[];
extern char data_0207b3d0[];
extern Struct_02094160 gSharedState;
extern short data_ov020_0227f5a4[][2];
extern short data_ov020_0227f5a6[][2];
extern Struct_02096fa8 data_02096fa8;

extern Script *func_0201f130(void *entry);
extern int Script_Start(Script *script);
extern int func_020202fc(int index, int value);
extern int func_020202b8(int option, int value);

void func_ov020_02275e90(Unk_022835d4 *self) {
    int i, set, key;
    u32 display;
    Ov020Picture *picture;
    Ov020Picture *stat;
    int j;
    Ov020Picture *effect;
    int k;
    Ov020Picture *extra;
    int n;
    Ov020BoardLocation *current, *last;

    MI_CpuClear32(&data_ov020_022835d4, sizeof(Unk_022835d4));
    self->unk0 = 0;
    self->unk4 = 0;
    self->unk8 = 0;
    self->unkc = 0;
    self->unk10 = 0;
    display = (REG_DISPCNT & 0x1f00) >> 8;
    REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((display | 1) << 8);
    self->unk0 = func_0201f130(data_02077f10);
    Script_Start(self->unk0);
    self->unk4 = func_0201f130(data_0207b3d0);
    Script_Start(self->unk4);
    key = gSharedState.unkb6c;
    set = 0;
    for (i = 0; i < 16; i++) {
        if (key == data_ov020_0227f5a4[i][0]) {
            set = data_ov020_0227f5a6[i][0];
            break;
        }
    }
    func_020202fc(5, set);
    func_020202fc(4, data_02096fa8.unk4_0);
    for (i = 0, picture = self->unk14; i < 46; i++, picture++) {
        picture->path[0] = 0;
        picture->unk20 = -1;
        picture->unk24 = 0;
        func_020202b8(i, (int)picture->path);
    }
    for (j = 0, stat = self->unk744; j < 10; j++, stat++) {
        stat->path[0] = 0;
        stat->unk20 = -1;
        stat->unk24 = 0;
        func_020202b8(j + 46, (int)stat->path);
        self->unka64[j][0] = 0;
    }
    for (i = 0, picture = self->unk8d4; i < 2; i++, picture++) {
        picture->path[0] = 0;
        picture->unk20 = -1;
        picture->unk24 = 0;
        func_020202b8(i + 56, (int)picture->path);
    }
    for (k = 0, effect = self->unk924; k < 6; k++, effect++) {
        effect->path[0] = 0;
        effect->unk20 = -1;
        effect->unk24 = 0;
        func_020202b8(k + 58, (int)effect->path);
    }
    for (n = 0, extra = self->unka14; n < 2; n++, extra++) {
        extra->path[0] = 0;
        extra->unk20 = -1;
        extra->unk24 = 0;
        func_020202b8(n + 64, (int)extra->path);
    }
    self->unkba4 = -1;
    self->unkba8 = -1;
    self->unkbac = 0;
    self->unkbb4 = 0;
    self->unkbb8 = 1;
    self->mode = 0;
    self->unkbc0 = 0;
    self->unkbc4 = -1;
    self->unkbc8 = 0;
    self->unkbcc = 0;
    self->unkbd8.player = 0;
    self->unkbd8.area = 31;
    for (i = 0, current = self->unkbda, last = self->unkbde; i < 2; i++, current++, last++) {
        current->player = (u16)i;
        current->area = 31;
        last->player = (u16)i;
        last->area = 31;
    }
    self->unkc08 = 0;
    self->unkc0c = 0;
    self->unkc10 = 0;
    for (i = 0; i < 3; i++) {
        self->unkc14[i] = 0;
    }
    self->unkc20 = 0;
    self->unkc58 = 0;
}
