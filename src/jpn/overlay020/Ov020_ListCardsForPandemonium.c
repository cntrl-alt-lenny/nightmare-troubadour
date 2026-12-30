#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/card_text.h"
#include "../game/ov020_list_actions.h"

extern int Card_IsArchfiend(int id);
extern unsigned int Card_GetLevel(int id);
void Ov020_ListCardsForPandemonium(int player, int unused, int limitArg) {
    unsigned int limit = limitArg;
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = gOv020_Duel_DeckCount[b0].value;
    if (cnt > idx) {
        Ov020CardWord *row = gOv020_Duel.players[b0].deck;
        Ov020Player *base = &gOv020_Duel.players[b0];
        do {
            int id = row->id;
            if (Card_IsMonster(id) != 0 && Card_IsArchfiend(id) != 0 && Card_GetLevel(id) < limit) {
                Ov020_AddToCardList(player, DECK, idx);
            }
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
}
