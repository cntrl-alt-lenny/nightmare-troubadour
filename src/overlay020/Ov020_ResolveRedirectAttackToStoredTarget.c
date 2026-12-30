#include "game/ov020_command_ids.h"
#include "game/ov020_chain.h"
#include "game/ov020_effect_choices.h"
#include "game/ov020_effect_steps.h"
#include "game/ov020_battle.h"
#include "game/ov020_queue.h"
#include "game/ov020_request.h"
#include "game/ov020_resolve.h"

int Ov020_ResolveRedirectAttackToStoredTarget(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (effect->effectNegated) {
            return 0;
        }
        if (Ov020_IsTargetStillThere(effect, 0, 0)) {
            int result = Ov020_GetTargetSlot(effect, 0);
            int targetPlayer = result & 0xff;
            int targetSlot = ((int)(u16)result >> 8) & 0xff;
            Ov020_QueueCommand((1 - effect->player ? DUEL_CMD_PLAYER_BIT : 0) |
                    DUEL_CMD_ATTACK_MONSTER, BATTLE.slot, targetSlot, targetPlayer);
            return 0x7f;
        }
        return 0;
    case 0x7f:
        Ov020_RequestDamageStep(1);
        return 0;
    }
    return 0;
}
