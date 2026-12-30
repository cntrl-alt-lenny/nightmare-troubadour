typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

extern int func_ov020_021bc208(int player, int slot, int effectId, int value);
extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int func_ov020_021bdd4c(int player, int idx);

int Ov020_CanActivateReviveUnmarkedSelf(Ov020Effect *effect, Ov020Effect *context) {
    if (func_ov020_021bc208(effect->player, 0xb, effect->id, 5) != 0) {
        return 0;
    }
    if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    return func_ov020_021bdd4c(effect->player, effect->copy) >= 0;
}
