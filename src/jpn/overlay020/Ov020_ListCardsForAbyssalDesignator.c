#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern u32 Card_GetType(int id);
extern u32 Card_GetAttribute(int id);
extern void Ov020_AddToCardList(int player, int loc, int idx);

/* The second parameter is not used. */
void Ov020_ListCardsForAbyssalDesignator(int player, int unused, int key) {
    u32 i = 0;

    if (i < gOv020_HandCounts[player & 1].value) {
        do {
            int id = gOv020_Duel.players[player & 1].hand[i].id;

            if ((u8)((u16)key >> 8) == Card_GetType(id) && (u8)key == Card_GetAttribute(id)) {
                Ov020_AddToCardList(player, 11, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].handCount);
    }
    i = 0;
    if (i < gOv020_Duel_DeckCount[player & 1].value) {
        do {
            int id = gOv020_Duel.players[player & 1].deck[i].id;

            if ((u8)((u16)key >> 8) == Card_GetType(id) && (u8)key == Card_GetAttribute(id)) {
                Ov020_AddToCardList(player, 13, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].deckCount);
    }
}
