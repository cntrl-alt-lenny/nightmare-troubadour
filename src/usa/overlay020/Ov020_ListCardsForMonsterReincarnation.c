#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_field.h"
#include "../game/ov020_effect_steps.h"
#include "../game/card_text.h"

/* Lists the monsters in the player's grave. */
void Ov020_ListCardsForMonsterReincarnation(int player, int unusedEffectId, int unusedFilter) {
    u32 i;

    i = 0;
    if (i < gOv020_Duel_GraveCount[player & 1].value) {
        do {
            if (Card_IsMonster(DUEL.players[player & 1].grave[i].id) != 0) {
                Ov020_AddToCardList(player, GRAVE, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].graveCount);
    }
}
