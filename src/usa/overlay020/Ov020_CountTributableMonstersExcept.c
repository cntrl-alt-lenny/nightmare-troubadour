#include "../game/ov020_player.h"

extern int Ov020_CountActiveCards(int id);
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);

int Ov020_CountTributableMonstersExcept(int tributingPlayer, int exceptPosition) {
    int player;
    int slot;
    int count = 0;

    if (Ov020_CountActiveCards(0x13f2) > 0) {
        return count;
    }
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot < 5; slot++) {
            if (Ov020_GetSlot(player, slot)->card.id != 0 &&
                    exceptPosition != (u16)((u8)player | ((u8)slot << 8))) {
                count += Ov020_CanTribute(tributingPlayer, player, slot);
            }
        }
    }
    return count;
}
