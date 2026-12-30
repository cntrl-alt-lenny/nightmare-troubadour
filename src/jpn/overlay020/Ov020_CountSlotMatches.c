#include "../game/ov020_player.h"

int Ov020_CountSlotMatches(int player, int cardId) {
    int slot;
    int count = 0;

    for (slot = 0; slot <= 10; slot++) {
        if (cardId == Ov020_GetSlot(player, slot)->card.id) {
            count++;
        }
    }
    return count;
}
