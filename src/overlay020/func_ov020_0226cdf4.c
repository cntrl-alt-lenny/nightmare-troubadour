typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;

typedef struct OamManager OamManager;

typedef struct {
    u32 attr;
    u16 tile;
} Sprite;

typedef struct {
    int unk0;
    int pad4;
    int unk8;
    int unkc;
    char pad10[8];
    int unk18;
    char pad1c[0x28];
    int unk44[2];
    int unk4c;
    int unk50;
} Ov020StatusPanel;

typedef struct {
    char pad0[0xb70];
    int unkb70;
    int padb74;
    u32 unkb78;
} Struct_02094160;

typedef struct {
    int unk0;
    int unk4;
} Ov020DuelInfo;

typedef struct {
    char pad0[0x9b4];
    int unk9b4;
} Unk_0228204c;

#define OBJ_PALETTE(n) ((u16 *)(0x05000200 + (n) * 0x20))

extern OamManager data_ov020_02282b14;
extern Struct_02094160 gSharedState;
extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_0228204c data_ov020_0228204c;
extern BOOL Wireless_HasActivity(void);
extern int Wireless_GetLinkLevel(void);
extern int NNS_G2dEntryOamManagerOam(OamManager *manager, const Sprite *entries, int count);
extern int rand(void);

static inline BOOL has_mark(void) {
    return gSharedState.unkb70 == 1 ? 1u : 0u;
}

void func_ov020_0226cdf4(Ov020StatusPanel *self) {
    Sprite sprite;
    int i;
    int x;
    int plateX;
    int turn;
    int digitX;

    sprite.attr = 0xc0002000;
    sprite.tile = 0x400;
    for (i = 0; i < 2; i++) {
        if (i == (gOv020_DuelInfo.unk4 ^ 1)) {
            x = (4 - self->unk8) * 16 + 207;
            sprite.tile = (sprite.tile & ~0x3ff) | 0xa0;
            if (Wireless_HasActivity()) {
                Sprite link;

                link.tile = (0x4c80 + Wireless_GetLinkLevel() * 256) / 32;
                link.attr = 0x40002001 | (((x + 32) & 0x1ff) << 16);
                NNS_G2dEntryOamManagerOam(&data_ov020_02282b14, &link, 1);
            }
        } else {
            x = 1 - (4 - self->unk8) * 16;
            sprite.tile = (sprite.tile & ~0x3ff) | 0x20;
            if (has_mark()) {
                Sprite mark;

                mark.attr = 0x40002001 | ((x & 0x1ff) << 16);
                mark.tile = (0x3a80 + gSharedState.unkb78 * 256) / 32;
                NNS_G2dEntryOamManagerOam(&data_ov020_02282b14, &mark, 1);
            }
        }
        if (self->unk4c > 128 && self->unk44[i] != 0 &&
                (self->unk50 == 1 || (u32)self->unk50 == 2)) {
            x += rand() % 5 - 2;
        }
        sprite.attr = ((x & 0x1ff) << 16) | ((sprite.attr & 0xfe00ff00) | 1);
        NNS_G2dEntryOamManagerOam(&data_ov020_02282b14, &sprite, 1);
    }
    if (self->unkc < 0) {
        return;
    }

    if ((self->unk18 > 128) ^ (self->unkc == (gOv020_DuelInfo.unk4 ^ 1))) {
        int distance = self->unk18 - 128;
        int edge;

        if (distance < 0) {
            distance = -distance;
        }
        edge = (4 - self->unk8) * 16 + 206;
        plateX = edge + (64 - distance / 2);
        sprite.tile = (sprite.tile & ~0x3ff) | 0xa0;
    } else {
        int distance = self->unk18 - 128;
        int edge;

        if (distance < 0) {
            distance = -distance;
        }
        edge = (4 - self->unk8) * 16;
        plateX = -(edge + (64 - distance / 2));
        sprite.tile = (sprite.tile & ~0x3ff) | 0x20;
    }

    digitX = plateX;
    turn = data_ov020_0228204c.unk9b4 + 1;
    if ((u32)turn >= 99) {
        turn = 99;
    }
    sprite.attr = 0x2000;
    sprite.tile = 0x400;
    digitX -= 15;
    while (turn != 0) {
        sprite.attr = (((digitX + 40) & 0x1ff) << 16) | ((sprite.attr & 0xfe00ff00) | 42);
        sprite.tile = (sprite.tile & ~0x3ff) | ((0x2400 + turn % 10 * 64) / 32);
        NNS_G2dEntryOamManagerOam(&data_ov020_02282b14, &sprite, 1);
        digitX -= 7;
        turn /= 10;
    }

    sprite.attr = (sprite.attr & ~0xc000c000) | 0xc0004000;
    sprite.tile = (sprite.tile & ~0xf000) | 0xf000;
    sprite.attr &= ~0xc00;
    sprite.attr &= ~0x2000;
    sprite.tile &= ~0x3ff;
    sprite.attr = (sprite.attr & 0xfe00ff00) | 18 | ((plateX & 0x1ff) << 16);
    NNS_G2dEntryOamManagerOam(&data_ov020_02282b14, &sprite, 1);
    sprite.attr = (sprite.attr & 0xfe00ff00) | ((plateX & 0x1ff) << 16);
    NNS_G2dEntryOamManagerOam(&data_ov020_02282b14, &sprite, 1);
    if ((self->unk18 > 128) ^ (self->unkc == gOv020_DuelInfo.unk4)) {
        OBJ_PALETTE(15)[15] = 0x7a6e;
        OBJ_PALETTE(15)[14] = 0x69c9;
    } else {
        OBJ_PALETTE(15)[15] = 0x459e;
        OBJ_PALETTE(15)[14] = 0x3519;
    }
}
