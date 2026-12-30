#include "game/ov020_areas.h"
#include "game/ov020_list_actions.h"
#include "game/ov020_chain.h"
#include "game/ov020_field.h"
#include "game/ov020_effect_steps.h"

extern u32 Card_GetType(int id);

void Ov020_ListCardsForGraveTraps(int player, int unusedEffectId, int unusedFilter) {
    u32 i = 0;

    if (DUEL.players[player & 1].graveCount <= i) {
        return;
    }
    do {
        if (Card_GetType(DUEL.players[player & 1].grave[i].id) == CARD_TYPE_TRAP) {
            Ov020_AddToCardList(player, GRAVE, i);
        }
        i++;
    } while (i < DUEL.players[player & 1].graveCount);
}
