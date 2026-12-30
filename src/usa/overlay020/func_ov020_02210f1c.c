#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_FindFreeMonsterZoneUncapped(int player);
extern int Ov020_CanSpecialSummon(int player);
extern void func_ov020_0223efb8(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);

int func_ov020_02210f1c(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player +
                            Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
        return 0;
    }
    if (Ov020_FindFreeMonsterZoneUncapped(effect->player) < 0) {
        return 0;
    }
    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    func_ov020_0223efb8(effect->player, &Ov020_GetSlot(effect->player, effect->slot)->card, 1, 1, 1);
    return 0;
}
