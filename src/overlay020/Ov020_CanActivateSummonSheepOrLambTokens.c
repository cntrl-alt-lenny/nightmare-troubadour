typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
extern int Ov020_CanSpecialSummon(int player);

int Ov020_CanActivateSummonSheepOrLambTokens(Ov020Effect *effect) {
    int need = 0;

    switch (effect->id) {
    case 0x12d2:
        need = 4;
        break;
    case 0x1710:
        need = 2;
        break;
    }
    if ((func_ov020_021ca8b8(effect->player, 11)->unk14 >> 16) & 1) {
        return 0;
    }
    if (Ov020_CountFreeMonsterZonesFor(effect, effect->player) < need) {
        return 0;
    }
    return Ov020_CanSpecialSummon(effect->player) != 0;
}
