#include "../game/ov020_request_values.h"
#include "../game/ov020_slot_stats.h"
#include "../game/ov020_field.h"
#include "game/ov020_effect_choices.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_queue.h"
#include "../game/ov020_queue_moves.h"
#include "../game/ov020_request.h"

/* targetIndex keeps the slot that the player of the card gives, dieAttempt the one that the other
 * player gives. */
int Ov020_ResolveCreatureSwap(Ov020Effect *effect, Ov020Effect *context) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        return func_ov020_022293b0(effect, context) ? 0x7f : 0;
    case 0x7f:
        Ov020_RequestChooseEffectTarget(effect->player, effect->id, effect->player);
        return 0x7e;
    case 0x7e:
        EFFECTS.targetIndex = (data_ov020_022803cc.replyValues[0] >> 8) & 0xff;
        Ov020_RequestChooseEffectTarget(1 - effect->player, effect->id, effect->player);
        return 0x7d;
    case 0x7d:
        EFFECTS.dieAttempt = (data_ov020_022803cc.replyValues[0] >> 8) & 0xff;
        return 0x7c;
    case 0x7c:
        if (Ov020_IsSlotUnaffectedByEffect(effect, effect->player, EFFECTS.targetIndex)) {
            return 0;
        }
        if (!Ov020_CanChangeControl(effect->player, EFFECTS.targetIndex, effect->id)) {
            return 0;
        }
        if (Ov020_IsSlotUnaffectedByEffect(effect, 1 - effect->player, EFFECTS.dieAttempt)) {
            return 0;
        }
        if (!Ov020_CanChangeControl(1 - effect->player, EFFECTS.dieAttempt, effect->id)) {
            return 0;
        }
        Ov020_QueueAddSlotEffect(effect->player, EFFECTS.targetIndex, effect->id, 5,
                (u16)(1 - effect->player));
        Ov020_QueueAddSlotEffect(1 - effect->player, EFFECTS.dieAttempt, effect->id, 5,
                effect->player);
        Ov020_QueueSwapSlots(effect->player,
                (u16)((u8)effect->player | ((u8)EFFECTS.targetIndex << 8)),
                (u16)((u8)(1 - effect->player) | ((u8)EFFECTS.dieAttempt << 8)));
        return 0x7b;
    case 0x7b:
        Ov020_QueueSetSlotFlag(effect->player, EFFECTS.targetIndex, 20, 1);
        Ov020_QueueSetSlotFlag(1 - effect->player, EFFECTS.dieAttempt, 20, 1);
        return 0;
    default:
        return 0;
    }
}
