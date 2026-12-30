#include "../game/ov020_player_fields.h"
#include "../game/ov020_field.h"
#include "game/ov020_effect_choices.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_leave_field.h"
#include "../game/ov020_piles.h"

/* Discard the player's hand and then the opponent's, one card a call. Then request destruction of
 * all slots that do not fit Ov020_FitsSlotTheLawOfTheNormal, except this card's own slot. */
int Ov020_ResolveTheLawOfTheNormal(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN: {
        int player = effect->player;

        if (gOv020_HandCounts[player & 1].value == 0) {
            return 0x7f;
        }
        Ov020_DiscardHandCard(player, 0, 0);
        return RESOLVE_BEGIN;
    }
    case 0x7f: {
        int opponent = 1 - effect->player;

        if (gOv020_HandCounts[opponent & 1].value == 0) {
            return 0x7e;
        }
        Ov020_DiscardHandCard(opponent, 0, 1);
        return 0x7f;
    }
    case 0x7e: {
        /* The plain ~ gives other code. */
        int slotMask = Ov020_GetFittingSlots(effect) ^ 0xffffffff;

        Ov020_DestroySlots(effect, slotMask ^ (1 << (effect->player * 16 + effect->slot)));
        return 0;
    }
    default:
        return 0;
    }
}
