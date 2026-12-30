#include "game/ov020_list_actions.h"
#include "game/ov020_areas.h"
#include "game/ov020_slot_stats.h"
#include "game/ov020_field.h"
#include "game/ov020_effect_steps.h"
#include "game/card_text.h"
#include "game/ov020_summon_rules.h"

/* Lists the player's own removed monsters that are visible and can be summoned. */
void Ov020_ListCardsForVisibleRemovedSummons(int player, int unusedEffectId, int unusedFilter) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].removedCount; i++) {
        int id = DUEL.players[player & 1].removed[i].id;

        if (Card_IsMonster(id) != 0) {
            if (func_ov020_021c5014(player, player, i) != 0) {
                if (Ov020_IsCardVisible(player, REMOVED, i) != 0) {
                    Ov020_AddToCardList(player, REMOVED, i);
                }
            }
        }
    }
}
