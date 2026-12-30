#include "../game/ov020_player_fields.h"
#include "../game/ov020_slot_stats.h"
#include "game/ov020_areas.h"
#include "game/ov020_command_ids.h"
#include "../game/ov020_field.h"
#include "game/ov020_effect_choices.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_effect_steps.h"
#include "../game/card_data.h"
#include "../game/ov020_display_commands.h"
#include "../game/ov020_events.h"
#include "../game/ov020_field_counts.h"
#include "../game/ov020_piles.h"
#include "../game/ov020_queue.h"
#include "../game/ov020_queue_moves.h"
#include "../game/ov020_summon.h"
#include "../game/ov020_summon_rules.h"

/* Ov020_IsCardVisible  whether a card shows */

extern unsigned int Card_GetLevel(int id);

/* Goes through the top four cards of the deck: a card of frame 0 and level 3 or less is summoned, or
 * sent to the Graveyard if that is not possible. targets[0..3] keep the four copies, targets[4] whether
 * the player could Special Summon at the start, EFFECTS.targetIndex the number done. */
int Ov020_ResolveEnchantingFittingRoom(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        for (i = 0; i < 4; i++) {
            if (i >= DUEL.players[effect->player & 1].deckCount) {
                break;
            }
            effect->targets[i] = DUEL.players[effect->player & 1].deck[i].index * 2 +
                    DUEL.players[effect->player & 1].deck[i].player;
        }
        effect->targets[4] = Ov020_CanSpecialSummon(effect->player);
        EFFECTS.targetIndex = 0;
        Ov020_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        i = EFFECTS.targetIndex;
        if (i == 4) {
            return 0x64;
        }
        if (gOv020_Duel_DeckCount[effect->player & 1].value == 0) {
            return 0x64;
        }
        Ov020_QueueCommand((u16)((effect->player ? DUEL_CMD_PLAYER_BIT : 0) |
                        DUEL_CMD_REORDER_DECK_CARD),
                DECK, effect->targets[i], 0);
        return 0x7e;
    case 0x7e:
        if (Ov020_IsCardVisible(effect->player, DECK, 0) == 0) {
            Ov020_QueueFlipDeckTopDisplay(effect->player);
        }
        Ov020_QueueShowTargetAtDeckTop(effect->player);
        if (Card_GetFrame(DUEL.players[effect->player & 1].deck[0].id) == 0 &&
                (int)Card_GetLevel(DUEL.players[effect->player & 1].deck[0].id) <= 3) {
            if (effect->targets[4] != 0 && Ov020_CountFreeMonsterZones(effect->player) != 0) {
                Ov020_StartSpecialSummonAskPosition(effect->player,
                        DUEL.players[effect->player & 1].deck, 1,
                        effect->id << 16);
            } else {
                Ov020_SendDeckTopToGrave(effect->player, 1, 0);
            }
        } else {
            if (Ov020_IsCardVisible(effect->player, DECK, 0) == 0) {
                Ov020_QueueFlipDeckTopDisplay(effect->player);
            }
        }
        EFFECTS.targetIndex++;
        return 0x7f;
    case 0x64:
        Ov020_EndEventGroup();
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    default: return 0;
    }
}
