#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_field.h"
#include "../game/ov020_effect_steps.h"
#include "../game/card_data.h"
#include "../game/card_text.h"
#include "../game/ov020_summon_rules.h"

void Ov020_ListCardsForNormalGraveRevival(int player, int unusedEffectId, int unusedFilter) {
    int side = player & 1;
    unsigned int i = 0;
    Ov020CardWord *row;

    if (gOv020_Duel_GraveCount[side].value <= i) {
        return;
    }
    row = DUEL.players[side].grave;
    do {
        int id = row->id;
        if (Card_IsMonster(id) != 0 && Card_GetFrame(id) == 0 && Ov020_CanSpecialSummonFromGrave(player, player,
                i) != 0) {
            Ov020_AddToCardList(player, GRAVE, i);
        }
        i++;
        row++;
    } while (i < gOv020_Duel.players[side].graveCount);
}
