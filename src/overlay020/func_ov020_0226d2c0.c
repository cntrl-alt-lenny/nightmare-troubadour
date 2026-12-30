typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x58];
    int unk58;
} Ov020StatusPanel;

typedef struct {
    int player;
    int other;
    int direct;
} Ov020Battle;

typedef struct {
    int unk0;
    int localPlayer;
} Ov020DuelInfo;

typedef struct {
    int unk0;
    u8 pad4[0x28 - 4];
} Unk_0227f964;

typedef struct {
    u32 attr;
    u16 tile;
} Sprite;

typedef struct OamManager OamManager;

extern Ov020Battle gOv020_Battle;
extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_0227f964 data_ov020_0227f950[];
extern Unk_0227f964 data_ov020_0227f958[];
extern Unk_0227f964 data_ov020_0227f95c[];
extern Unk_0227f964 data_ov020_0227f960[];
extern OamManager data_ov020_02282b14;

extern int NNS_G2dEntryOamManagerOam(OamManager *manager, const Sprite *entries, int count);
extern int Card_GetDefence(int id);
extern int Card_GetAttack(int id);

void func_ov020_0226d2c0(Ov020StatusPanel *status, int side) {
    Sprite sprite;
    int x, player, defending, i, value, baseValue, tile;

    if (status->unk58 == 0) {
        return;
    }
    if (gOv020_Battle.direct != 0 && side != gOv020_Battle.player) {
        return;
    }
    sprite.attr = 0x2000;
    sprite.tile = 0;
    x = side == gOv020_DuelInfo.localPlayer ? 0x20 : 0x98;
    player = side == gOv020_Battle.player ? gOv020_Battle.player : 1 - gOv020_Battle.player;
    defending = (side != gOv020_Battle.player && data_ov020_0227f950[player].unk0 != 0) ? 1 : 0;
    for (i = 0; i < 3; i++) {
        sprite.attr = ((x & 0x1ff) << 16) | ((sprite.attr & 0xfe00ff00) | 0xb0);
        sprite.tile = (sprite.tile & ~0x3ff) | ((0x3d80 + ((defending * 3 + 10 + i) << 6)) / 32);
        NNS_G2dEntryOamManagerOam(&data_ov020_02282b14, &sprite, 1);
        x += 8;
    }
    x += 0x28;
    if (defending) {
        value = data_ov020_0227f960[player].unk0;
        baseValue = Card_GetDefence(data_ov020_0227f958[player].unk0);
    } else {
        value = data_ov020_0227f95c[player].unk0;
        baseValue = Card_GetAttack(data_ov020_0227f958[player].unk0);
    }
    if (value > baseValue) {
        tile = 0x4180;
    } else if (value < baseValue) {
        tile = 0x4400;
    } else {
        tile = 0x3d80;
    }
    do {
        sprite.attr = ((x & 0x1ff) << 16) | ((sprite.attr & 0xfe00ff00) | 0xb0);
        sprite.tile = (sprite.tile & ~0x3ff) | ((tile + ((value % 10) << 6)) / 32);
        NNS_G2dEntryOamManagerOam(&data_ov020_02282b14, &sprite, 1);
        value /= 10;
        x -= 8;
    } while (value != 0);
}
