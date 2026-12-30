#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Card_HasSameName(int first, int second);
extern int Ov020_CountActiveCards(int id);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForNamedDeckGraveOrHandSummon(int player, int effectId, int unusedFilter) {
    u32 i;
    int id; /* Not set for any other effect. */

    switch (effectId) {
    case 0x1610:
        id = 0x1377;
        break;
    case 0x1611:
        id = 0xfc9;
        break;
    case 0x167d:
        id = 0x167c;
        break;
    case 0x1713:
        id = 0x16f8;
        break;
    }
    i = 0;
    if (i < gOv020_Duel_DeckCount[player & 1].value) {
        do {
            if (Card_HasSameName(gOv020_Duel.players[player & 1].deck[i].id, id) != 0) {
                Ov020_AddToCardList(player, 13, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].deckCount);
    }
    if (Ov020_CountActiveCards(0x159d) == 0) {
        i = 0;
        if (i < gOv020_Duel_GraveCount[player & 1].value) {
            do {
                if (Card_HasSameName(gOv020_Duel.players[player & 1].grave[i].id, id) != 0) {
                    Ov020_AddToCardList(player, 14, i);
                }
                i++;
            } while (i < gOv020_Duel.players[player & 1].graveCount);
        }
    }
    i = 0;
    if (i < gOv020_HandCounts[player & 1].value) {
        do {
            if (Card_HasSameName(gOv020_Duel.players[player & 1].hand[i].id, id) != 0) {
                Ov020_AddToCardList(player, 11, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].handCount);
    }
}
