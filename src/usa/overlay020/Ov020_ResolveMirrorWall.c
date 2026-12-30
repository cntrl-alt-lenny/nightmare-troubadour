#include "../game/ov020_battle.h"
#include "../game/ov020_effect_steps.h"

extern int Ov020_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);

int Ov020_ResolveMirrorWall(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int attacker = gOv020_Battle.player;
    int attackerSlot = gOv020_Battle.slot;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player +
            (Ov020_GetSlot(effect->player, effect->slot)->card.index << 1)) {
        return 0;
    }
    if ((effect->event == 0x12 || effect->event == 0x13) && attacker != effect->player &&
            Ov020_GetSlotLinkKind(attacker, attackerSlot, effect->player, effect->slot) == 0) {
        Ov020_QueueAddSlotEffect(attacker, attackerSlot,
                (u16)((u8)effect->player | ((u8)effect->slot << 8)), 7, 0);
    }
    return 0;
}
