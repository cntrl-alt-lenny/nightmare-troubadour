#include "../game/ov020_turn_view.h"
#include "game/ov020_areas.h"
#include "../game/ov020_field.h"
#include "../game/ov020_effects.h"
#include "game/card_ids.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_display_commands.h"
#include "../game/ov020_events.h"
#include "../game/ov020_queue.h"
#include "../game/ov020_slot_effects.h"

int Ov020_ApplyDeckDevastationVirus(void) {
    int changed, pass, side;
    int nodeIndex;
    Ov020Node *node;
    int handIndex;

    changed = 0;
    for (pass = 0; pass < 2; pass++) {
        side = data_ov020_0227f9cc.turnPlayer ^ pass;
        if (!Ov020_SlotHasEffectKind(side, PLAYER_EFFECTS, DECK_DEVASTATION_VIRUS, 2)) {
            continue;
        }
        nodeIndex = Ov020_GetSlot(side, PLAYER_EFFECTS)->chain;
        while (nodeIndex) {
            node = &data_ov020_0227fb74[nodeIndex];
            nodeIndex = node->next;
            if (node->kind != 2 || node->effectId != DECK_DEVASTATION_VIRUS) {
                continue;
            }
            handIndex = Ov020_FindInHand(side, node->value);
            if (handIndex >= 0) {
                if (!changed) {
                    Ov020_QueueShowCardEffect(1 - side, DECK_DEVASTATION_VIRUS);
                }
                Ov020_DestroyHandCard(side, handIndex, &DUEL.players[side & 1].hand[handIndex], 1);
                changed = 1;
            }
            Ov020_QueueUpdateEffectNodeToClear(
                    side, PLAYER_EFFECTS, DECK_DEVASTATION_VIRUS, node->value);
        }
    }
    return changed;
}
