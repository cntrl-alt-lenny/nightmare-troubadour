#include "game/ov020_areas.h"
#include "game/ov020_list_actions.h"
#include "game/ov020_field.h"
#include "game/ov020_effect_steps.h"

void Ov020_ListCardsForEntireOwnGrave(int player, int unusedCard, int unusedFilter) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
        Ov020_AddToCardList(player, GRAVE, i);
    }
}
