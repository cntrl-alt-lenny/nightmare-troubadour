#include "game/ov020_field.h"
#include "game/ov020_areas.h"
#include "game/ov020_turn.h"
#include "game/ov020_chain.h"
#include "game/ov020_activation.h"
#include "game/ov020_slot_stats.h"

/* What the choosing player may do with a card in reply to the previous link, one bit per action. */
int Ov020_GetChainReplyActionMask(Ov020Effect *previousLink, int player, int area, u32 index) {
    int actions = 0;

    switch (area) {
    case HAND:
        if (index >= DUEL.players[player & 1].handCount) {
            return 0;
        }
        if (TURN.selectionPlayer == player) {
            if (func_ov020_021f0114(player, index, previousLink) != 0) {
                actions |= 1 << ACTION_ACTIVATE;
            }
        }
        break;
    case EXTRA_DECK:
    case DECK:
    case GRAVE:
    case REMOVED:
        actions |= func_ov020_0222c638(player, area);
        break;
    default:
        if (Ov020_CanActivateSlotAgainstEffect(TURN.selectionPlayer, player, area + index,
                    previousLink) != 0) {
            actions |= 1 << ACTION_ACTIVATE;
        }
        break;
    }
    return actions;
}
