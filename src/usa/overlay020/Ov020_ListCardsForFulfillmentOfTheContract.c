#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_field.h"
#include "game/ov020_effect_choices.h"
#include "../game/ov020_summon_rules.h"

extern int Card_IsRitualMonster(int id);

/* List the Ritual Monsters in the player's own grave that can be summoned. */
void Ov020_ListCardsForFulfillmentOfTheContract(int player, int unusedCard, int unusedFilter) {
    int side = player & 1;
    u32 graveIndex;
    Ov020CardWord *card;

    graveIndex = 0;
    if (gOv020_Duel_GraveCount[side].value <= graveIndex) {
        return;
    }
    card = DUEL.players[side].grave;
    do {
        if (Card_IsRitualMonster(card->id) != 0) {
            if (Ov020_CanSpecialSummonFromGrave(player, player, graveIndex) != 0) {
                Ov020_AddToCardList(player, GRAVE, graveIndex);
            }
        }
        graveIndex++;
        card++;
    } while (graveIndex < gOv020_Duel.players[side].graveCount);
}
