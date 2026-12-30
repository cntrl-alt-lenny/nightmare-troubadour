#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_field.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_effect_steps.h"

void Ov020_ListCardsForEntireOpponentGrave(int player, int unusedEffectId, int unusedFilter) {
    unsigned int i = 0;
    unsigned int opponent = 1 - player;
    unsigned int count = gOv020_Duel_GraveCount[opponent & 1].value;

    if (i >= count) {
        return;
    }
    do {
        Ov020_AddToCardList(opponent, GRAVE, i);
        i++;
    } while (i < ((Ov020Player *)((char *)&DUEL +
            (opponent & 1) * (int)sizeof(Ov020Player)))->graveCount);
}
