#include "../game/ov020_field.h"
#include "game/ov020_areas.h"
#include "../game/ov020_list_actions.h"
#include "../game/card_text.h"
#include "../game/ov020_summon_rules.h"

void Ov020_ListCardsForRevivalFromEitherGrave(int player, int unusedEffectId, int unusedFilter) {
    int j;
    int i;
    int side;

    for (i = 0; i < 2; i++) {
        side = player ^ i;
        for (j = 0; j < DUEL.players[side & 1].graveCount; j++) {
            if (Card_IsMonster(DUEL.players[side & 1].grave[j].id) && Ov020_CanSpecialSummonFromGrave(player,
                    side, j)) {
                Ov020_AddToCardList(side, GRAVE, j);
            }
        }
    }
}
