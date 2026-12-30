#include "../game/ov020_player.h"

extern int Card_CannotChangeControl(int x);
extern int Ov020_IsTrapMonster(int player, int slot);
extern int Ov020_FindFreeSpellZone(int player);

int Ov020_CanChangeControl(int player, int slot, int unused) {
    int cardId = Ov020_GetSlot(player, slot)->card.id;

    if (cardId == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 1;
    }
    if (~((Ov020_GetSlot(player, slot)->flags >> 1) & 1) &
        (Ov020_GetSlot(player, slot)->faceUp &
         ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1))) {
        if (Card_CannotChangeControl(cardId) != 0) {
            return 0;
        }
    }
    if (Ov020_IsTrapMonster(player, slot) != 0) {
        if (Ov020_FindFreeSpellZone(1 - player) < 0) {
            return 0;
        }
    }
    return 1;
}
