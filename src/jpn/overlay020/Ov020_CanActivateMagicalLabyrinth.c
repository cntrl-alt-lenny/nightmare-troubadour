#include "../game/ov020_effect.h"

extern int Ov020_GetEquippedSlot(int player, int slot);
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov020_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
extern int Ov020_IsZoneUsable(int player, int slot);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountInDeck(int player, int cardId);

int Ov020_CanActivateMagicalLabyrinth(Ov020Effect *effect, Ov020Effect *context) {
    int player = effect->player ^ effect->swapPlayer;
    int equipped = Ov020_GetEquippedSlot(effect->player, effect->slot);

    if (equipped == 0xffff) {
        return 0;
    }
    if (Ov020_CanTribute(player, (equipped & 0xff), (equipped >> 8) & 0xff) == 0) {
        return 0;
    }
    if (Ov020_CountFreeMonsterZonesFor(effect, player) == 0) {
        if ((u8)equipped != player || Ov020_IsZoneUsable((equipped & 0xff), (equipped >> 8) & 0xff) == 0) {
            return 0;
        }
    }
    if (Ov020_CanSpecialSummon(player) == 0) {
        return 0;
    }
    return Ov020_CountInDeck(player, 0x1117) != 0;
}
