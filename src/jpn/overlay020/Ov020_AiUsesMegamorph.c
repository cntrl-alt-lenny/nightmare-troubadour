#include "../game/ov020_field.h"
#include "game/ov020_ai_cards.h"
#include "../game/ov020_ai_targets.h"
#include "../game/ov020_slot_effects.h"
#include "../game/ov020_slot_stats.h"

int Ov020_AiUsesMegamorph(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int targetSlot;
    unsigned int player = effect->player;

    if (DUEL.players[player & 1].lifePoints < DUEL.players[(1 - player) & 1].lifePoints) {
        targetSlot = Ov020_AiPickEquipTarget(effect, effect->player, -1, 0);
        if (func_ov020_021bada8(effect->player, targetSlot, MEGAMORPH)) {
            targetSlot = Ov020_AiPickEquipTarget(effect, effect->player, targetSlot, 0);
        }
        if (targetSlot >= 0) {
            if (Ov020_GetSlotAttack(effect->player, targetSlot) >= 1500) {
                return 1;
            }
        }
        return 0;
    } else {
        return 0;
    }
}
