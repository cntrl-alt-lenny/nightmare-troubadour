#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_field.h"
#include "../game/ov020_effect_steps.h"

void Ov020_ListCardsForEntireOwnGrave(int player, int unusedCard, int unusedFilter) {
    u32 i;

    i = 0;
    if (i < gOv020_Duel_GraveCount[player & 1].value) {
        do {
            Ov020_AddToCardList(player, GRAVE, i);
            i++;
        } while (i < gOv020_Duel.players[player & 1].graveCount);
    }
}
