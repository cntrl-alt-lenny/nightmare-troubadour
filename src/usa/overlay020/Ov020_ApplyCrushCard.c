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

int Ov020_ApplyCrushCard(void) {
    int changed = 0;
    int player;
    u32 nodeIndex;
    Ov020Node *effect;
    int handIndex;
    int pass;

    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0227fc6c.turnPlayer ^ pass;
        if (Ov020_SlotHasEffectKind(player, PLAYER_EFFECTS, CRUSH_CARD, 2)) {
            nodeIndex = Ov020_GetSlot(player, PLAYER_EFFECTS)->chain;
            while (nodeIndex != 0) {
                effect = &data_ov020_0227fe14[nodeIndex];
                nodeIndex = effect->next;
                if (effect->kind == 2 && effect->effectId == CRUSH_CARD) {
                    handIndex = Ov020_FindInHand(player, effect->value);
                    if (handIndex >= 0) {
                        if (changed == 0) {
                            Ov020_QueueShowCardEffect(1 - player, CRUSH_CARD);
                        }
                        Ov020_DestroyHandCard(player, handIndex,
                                &DUEL.players[player & 1].hand[handIndex], 1);
                        changed = 1;
                    }
                    Ov020_QueueUpdateEffectNodeToClear(
                            player, PLAYER_EFFECTS, CRUSH_CARD, effect->value);
                }
            }
        }
    }
    return changed;
}
