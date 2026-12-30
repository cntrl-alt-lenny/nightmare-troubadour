#include "game/ov020_chain_state.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_player.h"
#include "game/ov020_turn_view.h"

extern int Card_IsMonster(int id);
extern int func_0202a464(int id);
extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);
extern int Ov020_HasSpellZoneForCard(int player, u32 id);
extern int Ov020_CountActiveCards(int id);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_021c45c8(int player, int cardId);
extern int Ov020_IsActivationTimingAllowed(Ov020Effect *effect, Ov020Effect *previous);
extern int Ov020_CheckEffectActivation(Ov020Effect *effect, Ov020Effect *other);

int Ov020_CanPlayHandOrSetCard(Ov020Effect *effect, Ov020Effect *other) {
    u32 i;

    if (effect->id == 0) {
        return 0;
    }
    if (effect->player == gOv020_DuelInfo.localPlayer) {
        data_ov020_0228204c.unka3c = 4;
    }
    effect->category = 0;
    if (effect->swapPlayer) {
        return 0;
    }
    if (effect->slot == 11) {
        if (Card_IsMonster(effect->id)) {
            if (func_0202a464(effect->id) == 0) {
                return 0;
            }
            if (effect->id != 0xfee) {
                effect->category = 2;
            }
        } else if (Card_GetType(effect->id) == 0x16) {
            if (Ov020_HasSpellZoneForCard(effect->player, effect->id) == 0) {
                return 0;
            }
            if (data_ov020_0228204c.turnPlayer != effect->player) {
                return 0;
            }
            if (Ov020_CountActiveCards(0x1390) != 0) {
                return 0;
            }
        } else {
            if (Ov020_SlotHasEffect(effect->player, 11, 0x14a5) == 0) {
                return 0;
            }
            if (Ov020_HasSpellZoneForCard(effect->player, effect->id) == 0) {
                return 0;
            }
        }
    } else {
        if (Card_IsMonster(effect->id)) {
            return 0;
        }
        if (effect->slot < 5u) {
            return 0;
        }
        if (Ov020_GetSlot(effect->player, effect->slot)->faceUp != 0) {
            return 0;
        }
        if ((Ov020_GetSlot(effect->player, effect->slot)->flags >> 19) & 1) {
            if (Card_GetType(effect->id) == 0x17 &&
                    func_ov020_021c45c8(effect->player, 0x146f) == 0) {
                if (effect->player == gOv020_DuelInfo.localPlayer) {
                    data_ov020_0228204c.unka3c = 1;
                }
                return 0;
            }
            if (Card_GetIcon(effect->id) == 5) {
                if (effect->player == gOv020_DuelInfo.localPlayer) {
                    data_ov020_0228204c.unka3c = 1;
                }
                return 0;
            }
        }
        if (Ov020_SlotHasEffect(effect->player, effect->slot, 0x1390)) {
            return 0;
        }
    }
    if (gOv020_Chain.eventCount == 0) {
        if (Ov020_IsActivationTimingAllowed(effect, other) && Ov020_CheckEffectActivation(effect, other)) {
            return 1;
        }
    } else {
        for (i = 0; i < gOv020_Chain.eventCount; i++) {
            effect->event = gOv020_Chain.events[i];
            effect->value = gOv020_Chain.details[i];
            if (Ov020_IsActivationTimingAllowed(effect, other) && Ov020_CheckEffectActivation(effect, other)) {
                return 1;
            }
        }
    }
    return 0;
}
