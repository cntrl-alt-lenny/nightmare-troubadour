#include "../game/ov020_request_values.h"
#include "../game/ov020_player_fields.h"
#include "game/ov020_choice_ids.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_field.h"
#include "game/ov020_effect_choices.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_display_commands.h"
#include "../game/ov020_queue.h"
#include "../game/ov020_queue_moves.h"
#include "../game/ov020_request.h"

extern int Card_HasSameName(int first, int second);

/* targets[0] is the declared card. If the other player's hand has it, it is removed from play: they
 * choose which one if there are several. If not, a random card of the hand of this
 * card's player is removed from play. */
int Ov020_ResolveDDDesignator(Ov020Effect *effect, Ov020Effect *context) {
    u32 i;
    int declaredId = effect->targets[0];

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN: {
        int count;

        if (Ov020_RunCanActivateTest(effect, context) == 0) {
            return 0;
        }
        Ov020_QueueSetHandOpen(1 - effect->player, 1);
        Ov020_QueueWait(30);
        count = Ov020_CountInHand(1 - effect->player, (u16)declaredId);
        if (count == 0) {
            return 0x78;
        }
        if (count == 1) {
            i = 0;
            if (i < gOv020_HandCounts[(1 - effect->player) & 1].value) {
                do {
                    if (Card_HasSameName(DUEL.players[(1 - effect->player) & 1].hand[i].id,
                            declaredId) != 0) {
                        data_ov020_022803cc.replyValues[0] = i;
                    }
                    i++;
                } while (i < gOv020_Duel.players[(1 - effect->player) & 1].handCount);
            }
            return 0x7e;
        }
        return 0x7f;
    }
    case 0x7f:
        Ov020_RequestDDDesignatorHandChoice(1 - effect->player, effect->id, declaredId);
        return 0x7e;
    case 0x7e:
        Ov020_QueueRemoveFromPlayByHandCopy(1 - effect->player,
                &DUEL.players[(1 - effect->player) & 1].hand[data_ov020_022803cc.replyValues[0]], 1);
        return 0x64;
    case 0x78:
        Ov020_ShowPrompt(effect->player, MSG_NO_HAND_TARGET);
        return 0x77;
    case 0x77:
        Ov020_RequestRandomHandIndexOrRemoval(effect->player, 1);
        return 0x64;
    case 0x64:
        Ov020_QueueSetHandOpen(1 - effect->player, 0);
        return 0;
    }
    return 0;
}
