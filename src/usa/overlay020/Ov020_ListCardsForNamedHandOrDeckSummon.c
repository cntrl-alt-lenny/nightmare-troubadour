#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int func_0202b960(int id, int *out);
extern int Card_HasSameName(int first, int second);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForNamedHandOrDeckSummon(int player, int effectId, int filter) {
    int candidates[2] = {0, 0};
    u32 i;
    int id;

    switch (effectId) {
    case 0xfb6:
        candidates[0] = 0x146e;
        break;
    case 0x10e4:
        candidates[0] = 0xfe4;
        candidates[1] = 0xfe5;
        break;
    case 0x15e0:
        candidates[0] = 0xfa7;
        break;
    case 0x1642:
        candidates[0] = 0x1643;
        break;
    case 0x167e:
        candidates[0] = 0xfc9;
        break;
    case 0x17f5:
        func_0202b960(filter, candidates);
        break;
    case 0x1817:
        candidates[0] = 0x181a;
        break;
    }

    i = 0;
    if (gOv020_HandCounts[player & 1].value > i) {
        do {
            id = gOv020_Duel.players[player & 1].hand[i].id;
            if (Card_HasSameName(candidates[0], id) || Card_HasSameName(candidates[1], id)) {
                Ov020_AddToCardList(player, 11, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].handCount);
    }

    i = 0;
    if (gOv020_Duel_DeckCount[player & 1].value > i) {
        do {
            id = gOv020_Duel.players[player & 1].deck[i].id;
            if (Card_HasSameName(candidates[0], id) || Card_HasSameName(candidates[1], id)) {
                Ov020_AddToCardList(player, 13, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].deckCount);
    }
}
