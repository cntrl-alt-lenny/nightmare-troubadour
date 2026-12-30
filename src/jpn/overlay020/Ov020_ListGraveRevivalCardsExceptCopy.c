#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_field.h"
#include "game/ov020_effect_choices.h"
#include "../game/card_text.h"
#include "../game/ov020_summon_rules.h"

/* List the monsters in the player's own grave that can be summoned, except one copy. */
void Ov020_ListGraveRevivalCardsExceptCopy(int player, int unusedCard, int exceptCopy) {
    int side = player & 1;
    u32 graveIndex;
    Ov020CardWord *card;

    graveIndex = 0;
    if (gOv020_Duel_GraveCount[side].value <= graveIndex) {
        return;
    }
    card = DUEL.players[side].grave;
    do {
        if (Card_IsMonster(card->id) != 0 &&
                Ov020_CanSpecialSummonFromGrave(player, player, graveIndex) != 0) {
            if (exceptCopy != COPY_AT(card)) {
                Ov020_AddToCardList(player, GRAVE, graveIndex);
            }
        }
        graveIndex++;
        card++;
    } while (graveIndex < gOv020_Duel.players[side].graveCount);
}
