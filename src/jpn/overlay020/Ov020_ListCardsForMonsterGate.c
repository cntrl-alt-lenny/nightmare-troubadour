#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/card_text.h"
#include "../game/ov020_list_actions.h"

extern int Card_IsSpecialSummonOnly(int card);

void Ov020_ListCardsForMonsterGate(int player, int unused1, int unused2) {
    unsigned int i = 0;
    if (i < gOv020_Duel_DeckCount[player & 1].value) {
        do {
            int id = gOv020_Duel.players[player & 1].deck[i].id;
            if (Card_IsMonster(id) && !Card_IsSpecialSummonOnly(id))
                Ov020_AddToCardList(player, DECK, i);
        } while (++i < gOv020_Duel.players[player & 1].deckCount);
    }
}
