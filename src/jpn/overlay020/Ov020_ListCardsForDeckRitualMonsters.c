#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_field.h"
#include "../game/ov020_effect_steps.h"
#include "../game/card_data.h"
#include "../game/card_text.h"

/* List Ritual Monsters in the Deck. */
void Ov020_ListCardsForDeckRitualMonsters(int player, int unusedEffectId, int unusedFilter) {
    u32 i;

    i = 0;
    if (i < gOv020_Duel_DeckCount[player & 1].value) {
        do {
            int id = DUEL.players[player & 1].deck[i].id;

            if (Card_IsMonster(id) != 0) {
                if (Card_GetFrame(id) == 3) {
                    Ov020_AddToCardList(player, DECK, i);
                }
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].deckCount);
    }
}
