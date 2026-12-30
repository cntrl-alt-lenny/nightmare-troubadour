typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u32 unk0;
} Ov020CardWord;

typedef struct {
    char pad0[0x158];
    Ov020CardWord hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];

extern int func_ov020_021bdc34(int player, int copy);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern void func_ov020_022410f8(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);

int Ov020_ResolveSummonSelfFromHand(Ov020Effect *effect) {
    int handIndex = func_ov020_021bdc34(effect->player, effect->copy);

    if (handIndex < 0) {
        return 0;
    }
    if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
        return 0;
    }
    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    func_ov020_022410f8(effect->player, &data_ov020_0228104c[effect->player & 1].hand[handIndex], 1, 0);
    return 0;
}
