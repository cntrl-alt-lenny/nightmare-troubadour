#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_field.h"
#include "../game/ov020_effect_steps.h"
#include "../game/card_text.h"

extern unsigned int Card_GetLevel(int id);
extern unsigned int Card_GetType(int id);

void Ov020_ListCardsForDeckWarriorsUpToLevelFour(int player, int unusedEffectId, int unusedFilter) {
    unsigned int i;

    i = 0;
    if (gOv020_Duel_DeckCount[player & 1].value > i) {
        do {
            int id = DUEL.players[player & 1].deck[i].id;
            if (Card_IsMonster(id) && (int)Card_GetLevel(id) <= 4 && Card_GetType(id) == 0xf) {
                Ov020_AddToCardList(player, DECK, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].deckCount);
    }
}
