#include "../game/ov020_player_fields.h"
#include "game/card_ids.h"
#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/card_text.h"
#include "../game/ov020_list_actions.h"

void Ov020_ListCardsForMagicalHats(int player, int unused1, int unused2) {
    unsigned int i = 0;
    Ov020CardWord *p;
    if (gOv020_Duel_DeckCount[player & 1].value > i) {
        p = gOv020_Duel.players[player & 1].deck;
        do {
            if (Card_IsMonster(p->id) == 0) {
                switch (p->id) {
                case SPIRIT_MESSAGE_I:
                case SPIRIT_MESSAGE_N:
                case SPIRIT_MESSAGE_A:
                case SPIRIT_MESSAGE_L:
                case CARD_ID_17AD:
                case CARD_ID_17AE:
                    break;
                default:
                    Ov020_AddToCardList(player, DECK, i);
                    break;
                }
            }
            i++;
            p++;
        } while (i < gOv020_Duel.players[player & 1].deckCount);
    }
}
