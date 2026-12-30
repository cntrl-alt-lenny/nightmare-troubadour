#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_field.h"
#include "../game/ov020_effect_steps.h"
#include "../game/card_text.h"

/* Every card in the player's graveyard that is not a monster. */
void Ov020_ListCardsForRecycle(int player, int unusedEffectId, int unusedFilter) {
    u32 i;

    i = 0;
    if (i < gOv020_Duel_GraveCount[player & 1].value) {
        do {
            if (Card_IsMonster(DUEL.players[player & 1].grave[i].id) == 0) {
                Ov020_AddToCardList(player, GRAVE, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].graveCount);
    }
}
