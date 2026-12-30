#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Card_HasSameName(int first, int second);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForNamedDeckSearch(int player, int effectId, int unusedFilter) {
    u32 i;
    int name; /* stays unset for any other effect, as in the original */
    Ov020CardWord *card;

    switch (effectId) {
    case 0x1308:
        name = 0x12e5;
        break;
    case 0x114f:
        name = 0x114f;
        break;
    case 0x1293:
        name = 0x1291;
        break;
    case 0x1626:
        name = 0x1626;
        break;
    case 0x139d:
        name = 0xfe4;
        break;
    case 0x1807:
        name = 0x180b;
        break;
    case 0x180b:
        name = 0x180c;
        break;
    case 0x180c:
        name = 0x1807;
        break;
    }
    i = 0;
    if (gOv020_Duel_DeckCount[player & 1].value > i) {
        card = gOv020_Duel.players[player & 1].deck;
        do {
            if (Card_HasSameName(card->id, name)) {
                Ov020_AddToCardList(player, 13, i);
            }
            i++;
            card++;
        } while (i < gOv020_Duel.players[player & 1].deckCount);
    }
}
