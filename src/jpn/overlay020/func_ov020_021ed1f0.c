#include "../game/ov020_duel_info.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_IsSlotProhibited(int player, int slot);
extern int Ov020_IsCardProhibited(int cardId, int copy);
extern int Card_IsNegationException12D3Or147E(int card);
extern int Card_GetFlipKind(int id);
extern int Ov020_CountActiveCards(int id);
extern u32 Card_GetType(int id);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Card_IsMonster(int id);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern int func_02029e8c(int id);
extern int func_ov020_021c23c8(int player, int cardId);
extern int Ov020_IsCardActiveAt(int player, int slot, int id);
extern int func_ov020_021bac78(int player, int slot, int sourceId);

int func_ov020_021ed1f0(Ov020Effect *effect) {
    int player = effect->player ^ effect->swapPlayer;
    int flags;
    int i;
    int j;

    if (effect->slot <= 4) {
        if (Ov020_IsSlotProhibited(effect->player, effect->slot) != 0) {
            goto negated;
        }
    } else if (Ov020_IsCardProhibited(effect->id, effect->copy) != 0) {
        goto negated;
    }
    if (Card_IsNegationException12D3Or147E(effect->id) != 0) {
        return 0;
    }
    if (Card_GetFlipKind(effect->id) == 1 && Ov020_CountActiveCards(0x148e) != 0) {
        goto negated;
    }
    if (Card_GetType(effect->id) == 0x17 && Ov020_SlotHasEffect(0, 11, 0x188e) != 0) {
        goto negated;
    }
    if (Card_IsMonster(effect->id) == 0 || (effect->slot >= 5 && effect->slot <= 10)) {
        if (Ov020_SlotHasEffect(0, 11, 0x1407) != 0) {
            goto negated;
        }
        if (Ov020_SlotHasEffect(0, 11, 0x1684) != 0) {
            goto negated;
        }
        if (Ov020_SlotHasEffectValue(player, 11, 0x1679, 2) != 0) {
            goto negated;
        }
    } else if (Ov020_SlotHasEffectValue(player, 11, 0x1679, 1) != 0) {
        goto negated;
    }
    if ((effect->category == 0 || effect->category == 3) && data_ov020_0227f9cc.phase != 0) {
        flags = func_02029e8c(effect->id);
        if ((flags & 1) && func_ov020_021c23c8(1 - player, 0x178b) != 0) {
            goto negated;
        }
        if ((flags & 2) && func_ov020_021c23c8(player, 0x178b) != 0) {
            goto negated;
        }
    }
    if (effect->slot <= 10 || effect->category == 0) {
        if (Card_GetType(effect->id) == 0x17) {
            for (i = 0; i < 2; i++) {
                for (j = 0; j <= 4; j++) {
                    /* the result is not used in the original either */
                    Ov020_GetSlot(i, j);
                    if (Ov020_IsCardActiveAt(i, j, 0x1296) != 0) {
                        if (effect->player != i) {
                            goto negated;
                        }
                        if (func_ov020_021bac78(i, j, 0x12d3) == 0) {
                            goto negated;
                        }
                    }
                }
            }
            if (Ov020_SlotHasEffect(1 - effect->player, 11, 0x1840) != 0) {
                goto negated;
            }
        } else if (Card_IsMonster(effect->id) == 0 && (effect->slot >= 5 || effect->category == 0)) {
            if (Ov020_CountActiveCards(0x15da) != 0) {
                goto negated;
            }
        }
    }
    if (effect->category == 0 && effect->slot <= 10
        && func_ov020_021bac78(effect->player, effect->slot, 0x184a) != 0) {
        goto negated;
    }
    if ((effect->category == 0 || effect->category == 2) && Card_IsMonster(effect->id) == 0) {
        if (Ov020_SlotHasEffectValue(player, 11, 0x1664, effect->copy) != 0) {
            goto negated;
        }
        if (Ov020_SlotHasEffectValue(player, 11, 0x16dd, effect->id) != 0) {
            goto negated;
        }
    }
    return 0;

negated: /* All negation checks share this exit, including those inside the slot loops. */
    if (player == gOv020_DuelInfo.localPlayer) {
        data_ov020_0227f9cc.unka3c = 0x14;
    }
    return 1;
}
