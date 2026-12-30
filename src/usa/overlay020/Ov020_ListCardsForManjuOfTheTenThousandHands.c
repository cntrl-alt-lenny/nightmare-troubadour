#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_field.h"
#include "../game/ov020_effect_steps.h"
#include "../game/card_data.h"

enum { FRAME_RITUAL = 3, ICON_RITUAL = 6 };

extern u32 Card_GetIcon(int id);

/* Ritual Monsters and Ritual Spells in the player's deck. */
void Ov020_ListCardsForManjuOfTheTenThousandHands(int player,
    int unusedEffectId, int unusedFilter) {
    u32 i;

    i = 0;
    if (i < gOv020_Duel_DeckCount[player & 1].value) {
        do {
            int id = DUEL.players[player & 1].deck[i].id;

            if (Card_GetFrame(id) == FRAME_RITUAL || Card_GetIcon(id) == ICON_RITUAL) {
                Ov020_AddToCardList(player, DECK, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].deckCount);
    }
}
