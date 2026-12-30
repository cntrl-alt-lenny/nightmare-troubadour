#include "../game/ov020_player.h"

extern int Card_IsMonster(int id);
extern int Card_HasSameName(int first, int second);

int Ov020_CountFaceUpCardsOfExcept(int player, int cardId, int exceptSlot) {
    int i;
    int count = 0;

    if (Card_IsMonster(cardId) != 0) {
        for (i = 0; i < 5; i++) {
            int id = Ov020_GetSlot(player, i)->card.id;
            if (id > 0 && i != exceptSlot && Card_HasSameName(id, cardId) != 0 &&
                    Ov020_GetSlot(player, i)->faceUp != 0) {
                count++;
            }
        }
    } else {
        for (i = 5; i <= 10; i++) {
            int id = Ov020_GetSlot(player, i)->card.id;
            if (id > 0 && i != exceptSlot && id == cardId &&
                    Ov020_GetSlot(player, i)->faceUp != 0 &&
                    ((Ov020_GetSlot(player, i)->flags >> 1) & 1) == 0) {
                count++;
            }
        }
    }
    return count;
}
