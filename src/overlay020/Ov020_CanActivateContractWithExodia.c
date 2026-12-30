typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
} Ov020Effect;

extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Ov020_CountInGraveByExactId(int side, u32 id);
extern int Ov020_CountInHand(int player, int cardId);

int Ov020_CanActivateContractWithExodia(Ov020Effect *effect, Ov020Effect *context) {
    if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    if (Ov020_CountInGraveByExactId(effect->player, 0xfb7) == 0) {
        return 0;
    }
    if (Ov020_CountInGraveByExactId(effect->player, 0xfb8) == 0) {
        return 0;
    }
    if (Ov020_CountInGraveByExactId(effect->player, 0xfb9) == 0) {
        return 0;
    }
    if (Ov020_CountInGraveByExactId(effect->player, 0xfba) == 0) {
        return 0;
    }
    if (Ov020_CountInGraveByExactId(effect->player, 0xfbb) == 0) {
        return 0;
    }
    return Ov020_CountInHand(effect->player, 0x1645) != 0;
}
