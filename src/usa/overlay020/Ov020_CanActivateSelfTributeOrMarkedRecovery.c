#include "../game/ov020_list_actions.h"
#include "../game/ov020_slot_effects.h"
#include "game/ov020_areas.h"
#include "../game/ov020_turn.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_activation_summon.h"
#include "../game/ov020_summon_rules.h"

int Ov020_CanActivateSelfTributeOrMarkedRecovery(Ov020Effect *effect, Ov020Effect *context) {
    if (effect->category != OFF_FIELD_TRIGGER) {
        if (Ov020_CanTribute(effect->player ^ effect->swapPlayer, effect->player,
                effect->slot) == 0) {
            return 0;
        }
    } else {
        if (context != 0) {
            return 0;
        }
        if (TURN.turnPlayer != effect->player) {
            return 0;
        }
        if (gOv020_Duel.flags & 1) {
            return 0;
        }
        if (Ov020_SlotHasEffect(effect->player, PLAYER_EFFECTS, effect->id) == 0) {
            return 0;
        }
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            return 0;
        }
    }
    return 1;
}
