#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_field.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_summon_rules.h"

extern unsigned int Card_GetType(int id);

/* Lists the revivable cards of card type 13 in the grave, without any copy of the asking card. */
void Ov020_ListCardsForOtherPlantGraveRevival(int player, int card, int unusedArg) {
    u32 i = 0;
    Ov020CardWord *graveCard;

    if (i < gOv020_Duel_GraveCount[player & 1].value) {
        graveCard = DUEL.players[player & 1].grave;
        do {
            if (Card_GetType(graveCard->id) == 13 && card != graveCard->id) {
                if (Ov020_CanSpecialSummonFromGrave(player, player, i) != 0) {
                    Ov020_AddToCardList(player, GRAVE, i);
                }
            }
            i++;
            graveCard++;
        } while (i < gOv020_Duel.players[player & 1].graveCount);
    }
}
