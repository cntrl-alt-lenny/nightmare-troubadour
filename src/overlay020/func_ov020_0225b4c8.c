typedef unsigned short u16;
typedef unsigned int u32;

typedef struct OamManager OamManager;

typedef struct {
    u32 attr;
    u16 tile;
} Sprite;

typedef struct {
    char pad0[0x1c];
    int unk1c;
    int unk20;
    int unk24;
    char pad28[0x30 - 0x28];
    int unk30;
    char pad34[0x4c - 0x34];
    int unk4c;
} Ov020Rewards;

typedef struct {
    int unk0;
    u32 unk4_0 : 3;
    u32 unk4_3 : 29;
    char pad8[0x5f8 - 8];
    int unk5f8;
    int unk5fc;
} Struct_02096fa8;

typedef struct {
    char pad0[0xf4];
    u16 unkF4;
} Unk_020974a8;

extern Unk_020974a8 data_020974a8;
extern Struct_02096fa8 data_02096fa8;
extern OamManager gOv020_BoardOamManager;

extern int NNS_G2dEntryOamManagerOam(OamManager *manager, const Sprite *entries, int count);
extern unsigned int func_02012f0c(int level);
extern void Ov020_DrawResultLabel(int x, int y, int tileOffset, int palette);

static inline void setPosition(Sprite *sprite, int x, int y) {
    sprite->attr = (sprite->attr & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

static inline void setTile(Sprite *sprite, int offset) {
    sprite->tile = (sprite->tile & ~0x3ff) | (offset / 128);
}

void func_ov020_0225b4c8(Ov020Rewards *rewards) {
    Sprite sprite;
    int value;
    int x;

    if (rewards->unk30 < 8) {
        return;
    }
    sprite.attr = 0x40000000;
    sprite.tile = 0x6000;
    value = data_020974a8.unkF4 > 99 ? 99 : data_020974a8.unkF4;
    x = 0x4e;
    if (data_02096fa8.unk4_0 != 0) {
        x += 0x10;
    }
    do {
        setPosition(&sprite, x, 0x84);
        setTile(&sprite, value % 10 * 0x80 + 0xde80);
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
        x -= 10;
        value /= 10;
    } while (value != 0);

    value = func_02012f0c(data_020974a8.unkF4) - data_02096fa8.unk5f8;
    if (value < 0) {
        value = 0;
    }
    x = 0xb6;
    do {
        setPosition(&sprite, x, 0x84);
        setTile(&sprite, value % 10 * 0x80 + 0xde80);
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
        x -= 10;
        value /= 10;
    } while (value != 0);

    sprite.attr &= ~0xc00;
    sprite.tile = (sprite.tile & ~0xf000) | 0x7000;
    value = data_02096fa8.unk5fc;
    x = 0xb6;
    do {
        setPosition(&sprite, x, 0x94);
        setTile(&sprite, value % 10 * 0x80 + 0xde80);
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
        x -= 10;
        value /= 10;
    } while (value != 0);

    sprite.attr &= ~0xc00;
    sprite.tile = (sprite.tile & ~0xf000) | 0x9000;
    if (rewards->unk24 > 0) {
        setPosition(&sprite, 0xdc, 0x15);
        setTile(&sprite, (rewards->unk1c == 1) * 0x80 + 0xd880);
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
    }
    if (rewards->unk24 + 0x68 < rewards->unk20 * 16) {
        setPosition(&sprite, 0xdc, 0x6c);
        setTile(&sprite, ((rewards->unk1c == 2) + 2) * 0x80 + 0xd880);
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
    }
    rewards->unk1c = 0;

    sprite.attr = 0x40004000;
    sprite.tile = 0x8000;
    if (data_02096fa8.unk4_0 == 0) {
        setPosition(&sprite, 0x70, 0x89);
        setTile(&sprite, 0xcf00);
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
        setPosition(&sprite, 0xc2, 0x89);
        setTile(&sprite, 0xcf80);
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
        setPosition(&sprite, 0xc2, 0x99);
        setTile(&sprite, 0xd000);
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
    } else {
        setPosition(&sprite, 0x70, 0x81);
        setTile(&sprite, 0xcf00);
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
        setPosition(&sprite, 0x70, 0x89);
        setTile(&sprite, 0xcf80);
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
        setPosition(&sprite, 0xc2, 0x89);
        setTile(&sprite, 0xd000);
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
    }
    Ov020_DrawResultLabel(0x80 - rewards->unk4c / 2, 3, 0xda80, 5);
    Ov020_DrawResultLabel(0x28, 0x84, 0xe380, 6);
    Ov020_DrawResultLabel(0x28, 0x94, 0xe780, 7);
}
