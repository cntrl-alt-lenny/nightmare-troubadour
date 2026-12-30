#include "../game/ov020_summon.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_FindFreeMonsterZoneUncapped(int player);
extern int Ov020_CanSpecialSummon(int player);

int func_ov020_02208eb0(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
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
    Ov020_StartSpecialSummonAskPosition(effect->player, &Ov020_GetSlot(effect->player, effect->slot)->card, 1, 1);
    return 0;
}
