typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

typedef struct OamManager OamManager;

typedef struct {
    u32 attr;
    u16 tile;
} Sprite;

typedef struct {
    int unk0;
    int pad4;
    int unk8;
    char padc[0x54];
    int unk60;
} Ov020StatusPanel;

typedef struct {
    char pad0[0xb84];
    int unkb84;
} Struct_02094160;

extern OamManager data_ov020_02282b14;
extern Struct_02094160 gSharedState;
extern void func_020420c8(int *matrix, int x, int y);
extern int NNS_G2dEntryOamManagerAffine(OamManager *s, int *values);
extern int NNS_G2dEntryOamManagerOam(OamManager *manager, const Sprite *entries, int count);
extern void func_ov020_0226e2c0(void *unused, int kind, int number);
extern void Blend_SetWeightsAndBrightness(volatile u16 *reg, int topPlanes, int bottomPlanes,
        int topWeight, int bottomWeight, int brightness);
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);

static inline void set_window_planes(volatile u16 *reg, int planes, int effect) {
    u32 value = (*reg & ~0x3f) | planes;

    if (effect) {
        value |= 0x20;
    }
    *reg = value;
}

static inline void set_position(Sprite *sprite, int x, int y) {
    sprite->attr = (sprite->attr & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void func_ov020_0226c3dc(Ov020StatusPanel *self) {
    int matrix[4];
    Sprite sprite;
    int amount;

    if (self->unk0 == 0) {
        return;
    }
    amount = self->unk60;
    if (amount == 0) {
        return;
    }
    if (self->unk8 * 4 <= amount) {
        amount = self->unk8 * 4;
    }
    if (amount > 16) {
        amount = 16;
    }
    func_020420c8(matrix, 0x1000, 0x10000 / (amount > 1 ? amount : 1));
    sprite.attr = 0xc0006100 | (NNS_G2dEntryOamManagerAffine(&data_ov020_02282b14, matrix) << 25);
    sprite.tile = 0;
    if (self->unk60 <= 48) {
        int offset = (16 - self->unk60 % 16) * 256 / 16;
        int i;

        for (i = 0; i < 3; i++) {
            sprite.tile = (sprite.tile & ~0x3ff) | ((0x5080 + i * 0x800) / 32);
            if (self->unk60 >= 16) {
                set_position(&sprite, 32 + i * 64, 0x50);
                NNS_G2dEntryOamManagerOam(&data_ov020_02282b14, &sprite, 1);
            }
            set_position(&sprite, 32 + i * 64 - offset, 0x50);
            NNS_G2dEntryOamManagerOam(&data_ov020_02282b14, &sprite, 1);
            set_position(&sprite, 32 + i * 64 + offset, 0x50);
            NNS_G2dEntryOamManagerOam(&data_ov020_02282b14, &sprite, 1);
        }
    } else {
        int i;

        if (self->unk60 == 49) {
            func_ov020_0226e2c0(self, gSharedState.unkb84, 1);
        }
        if (self->unk60 < 64) {
            sprite.attr = (sprite.attr & ~0xc00) | 0x400;
            sprite.tile &= ~0xf000;
        }
        for (i = 0; i < 3; i++) {
            set_position(&sprite, 32 + i * 64, 0x50);
            sprite.tile = (sprite.tile & ~0x3ff) | ((0x5080 + i * 0x800) / 32);
            NNS_G2dEntryOamManagerOam(&data_ov020_02282b14, &sprite, 1);
        }
    }
    if (amount != 0) {
        set_window_planes((volatile u16 *)0x04000048, 0x1f, 1);
        set_window_planes((volatile u16 *)0x0400004a, 0x1f, 0);
        *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0xe000) | 0x2000;
        *(volatile u16 *)0x04000040 = 0x1ff;
        *(volatile u16 *)0x04000044 = (((96 - amount) << 8) & 0xff00) | ((96 + amount) & 0xff);
        if (self->unk60 > 48 && self->unk60 < 64) {
            Blend_SetWeightsAndBrightness((volatile u16 *)0x04000050, 0x2f, 1, 16,
                    64 - self->unk60, -12);
        } else {
            G2x_SetPlaneBrightness((volatile u16 *)0x04000050, 0x2f, -12);
        }
    } else {
        *(volatile u32 *)0x04000000 &= ~0xe000;
        *(volatile u16 *)0x04000050 = 0;
    }
    self->unk60 += 2;
}
