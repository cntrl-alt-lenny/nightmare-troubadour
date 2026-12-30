typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

typedef struct {
    u8 pad0[0x414];
    Ov020CardWord unk414[(0x7cc - 0x414) / 4];
} UnkPlayer;

extern UnkState data_ov020_02280274;
extern Unk_02282a4c data_ov020_02282a4c;
extern UnkPlayer data_ov020_0228104c[];

extern int Ov020_CountListableCards(int player, int card, int filter);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern void func_ov020_02238d8c(int player, int effectId);
extern void func_ov020_02238d08(int player, int effectId, int value);
extern int func_ov020_021bdd4c(int player, int idx);
extern void func_ov020_022410f8(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);

int Ov020_ResolveGilasaurus(Ov020Effect *effect) {
    int side;
    Ov020CardWord *card;

    if (effect->effectNegated) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_CountListableCards(1 - effect->player, effect->id, 0) == 0) {
            return 0;
        }
        if (Ov020_CountFreeMonsterZones(1 - effect->player) == 0) {
            return 0;
        }
        if (Ov020_CanSpecialSummon(1 - effect->player) == 0) {
            return 0;
        }
        func_ov020_02238d8c(1 - effect->player, effect->id);
        return 0x7f;
    case 0x7f:
        if (data_ov020_02282a4c.unk6c == 0) {
            return 0;
        }
        func_ov020_02238d08(1 - effect->player, effect->id, 0);
        return 0x7e;
    case 0x7e:
        side = 1 - effect->player;
        card = &data_ov020_0228104c[side & 1].unk414[func_ov020_021bdd4c(side, data_ov020_02282a4c.unk6c)];
        func_ov020_022410f8(side, card, 1, 0x20);
        return 0x7d;
    default:
        return 0;
    }
}
