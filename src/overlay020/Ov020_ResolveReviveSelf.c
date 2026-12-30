typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Ov020CardWord;

typedef struct {
    char pad0[0x414];
    Ov020CardWord grave[0xee];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern int func_ov020_021bdd4c(int player, int idx);
extern int func_ov020_021c5168(int player, int gravePlayer, int graveIndex);
extern void func_ov020_022410f8(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);

int Ov020_ResolveReviveSelf(Ov020Effect *effect) {
    int graveIndex;

    if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
        return 0;
    }
    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    graveIndex = func_ov020_021bdd4c(effect->player, effect->copy);
    if (graveIndex >= 0) {
        if (func_ov020_021c5168(effect->player, effect->player, graveIndex) != 0) {
            func_ov020_022410f8(effect->player,
                    &data_ov020_0228104c[effect->player & 1].grave[graveIndex], 1,
                    (effect->id << 16) | 0x20);
        }
    }
    return 0;
}
