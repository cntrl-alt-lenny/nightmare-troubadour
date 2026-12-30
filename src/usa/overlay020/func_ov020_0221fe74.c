#include "../game/card_text.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int func_ov020_021c3fbc(int player, int card);

int func_ov020_0221fe74(int player, int id) {
    int total = 0;
    u32 i = 0;

    if (i < gOv020_HandCounts[player & 1].value) {
        do {
            int cardId = gOv020_Duel.players[player & 1].hand[i].id;

            if (Card_IsMonster(cardId)) {
                if (cardId == id) {
                    id = -1;
                } else {
                    total += func_ov020_021c3fbc(player, gOv020_Duel.players[player & 1].hand[i].index * 2 +
                                                             gOv020_Duel.players[player & 1].hand[i].player);
                }
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].handCount);
    }
    return total;
}
