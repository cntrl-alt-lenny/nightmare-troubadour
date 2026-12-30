#include "../game/ov020_request_values.h"
#include "../game/ov020_field.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_activation_summon.h"
#include "../game/ov020_leave_field.h"
#include "../game/ov020_request.h"
#include "../game/ov020_summon.h"

int Ov020_ResolveMonsterRelief(Ov020Effect *effect, Ov020Effect *context) {
    switch (EFFECTS.resolveResult) {
    case 0x80:
        if (Ov020_IsTargetStillThere(effect, 0, 0)) {
            int player, slot;
            int pair = Ov020_GetTargetSlot(effect, 0);
            player = (u8)pair;
            slot = (u8)((u16)pair >> 8);
            if (Ov020_EffectStillFitsSlot(effect, player, slot)) {
                EFFECTS.targetIndex = Ov020_GetSlot(player, slot)->card.player;
                Ov020_ReturnSlotToHand(effect, player, slot);
                return 0x7f;
            }
        }
        return 0;
    case 0x7f:
        effect->swapPlayer = (u16)(effect->player != EFFECTS.targetIndex);
        {
            int result = Ov020_CanActivateSummonFromHandList(effect, context);
            effect->swapPlayer = 0;
            if (!result) return 0;
        }
        Ov020_RequestChooseHandCard(EFFECTS.targetIndex, effect->id);
        return 0x7e;
    case 0x7e:
        Ov020_StartSpecialSummonAskPosition(EFFECTS.targetIndex,
                &DUEL.players[EFFECTS.targetIndex & 1].hand[data_ov020_022803cc.replyValues[0]], 1,
                effect->id << 16);
        return 0;
    }
    return 0;
}
