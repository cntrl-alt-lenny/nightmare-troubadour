#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
extern int Ov020_CanSpecialSummon(int player);

int Ov020_CanActivateSummonSheepOrLambTokens(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int need = 0;

    switch (effect->id) {
    case 0x12d2:
        need = 4;
        break;
    case 0x1710:
        need = 2;
        break;
    }
    if ((Ov020_GetSlot(effect->player, 11)->flags >> 16) & 1) {
        return 0;
    }
    if (Ov020_CountFreeMonsterZonesFor(effect, effect->player) < need) {
        return 0;
    }
    return Ov020_CanSpecialSummon(effect->player) != 0;
}
