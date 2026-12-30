#include "../game/ov020_player_fields.h"
#include "../game/ov020_turn_view.h"
#include "game/ov020_command_ids.h"
#include "../game/ov020_field.h"
#include "game/ov020_effect_choices.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_leave_field.h"
#include "../game/ov020_piles.h"
#include "../game/ov020_queue.h"
#include "../game/ov020_queue_moves.h"

/* The field, the graves and both hands go back to the decks. Then each player draws five cards. */
int Ov020_ResolveFiberJar(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        Ov020_ReturnSlotsToDeck(effect, -1);
        if (effect->event == EVENT_AFTER_DAMAGE) {
            func_ov020_021d4b24(effect, 0);
            func_ov020_021d4b24(effect, 1);
        }
        return 0x7f;
    case 0x7f:
        for (i = 0; i < 2; i++) {
            Ov020_QueueCommand((u16)(((data_ov020_0227f9cc.turnPlayer ^ i) ? DUEL_CMD_PLAYER_BIT : 0) |
                    DUEL_CMD_RETURN_GRAVE_TO_DECK), 1, 0, 0);
        }
        return 0x7e;
    case 0x7e: {
        int player = data_ov020_0227f9cc.turnPlayer;

        if (gOv020_HandCounts[player & 1].value == 0) {
            return 0x7d;
        }
        Ov020_QueueMoveCopyHandToDeck(player, 0, 1);
        return 0x7e;
    }
    case 0x7d: {
        int player = 1 - data_ov020_0227f9cc.turnPlayer;

        if (gOv020_HandCounts[player & 1].value == 0) {
            return 0x7c;
        }
        Ov020_QueueMoveCopyHandToDeck(player, 0, 1);
        return 0x7d;
    }
    case 0x7c:
        for (i = 0; i < 2; i++) {
            Ov020_QueueDeckShuffle(data_ov020_0227f9cc.turnPlayer ^ i);
        }
        return 0x7b;
    case 0x7b:
        for (i = 0; i < 2; i++) {
            Ov020_QueueEffectDraw(data_ov020_0227f9cc.turnPlayer ^ i, 5);
        }
        return 0;
    default:
        return 0;
    }
}
