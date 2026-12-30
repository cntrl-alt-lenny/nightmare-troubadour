#include "../game/ov020_player.h"

extern int Ov020_CountActiveCards(int id);
extern int func_ov020_021c16ac(int player, int slotPlayer, int slot);
extern int func_ov020_021c1484(int player, int cardId, int slotPlayer, int slot);

int func_ov020_021c13b0(int player, int cardId, int exceptPosition) {
    int slotPlayer;
    int slot;
    int count = 0;

    if (Ov020_CountActiveCards(0x13f2) > 0) {
        return 0;
    }
    for (slotPlayer = 0; slotPlayer < 2; slotPlayer++) {
        for (slot = 0; slot < 5; slot++) {
            if (Ov020_GetSlot(slotPlayer, slot)->card.id != 0 &&
                    exceptPosition != (u16)((u8)slotPlayer | ((u8)slot << 8)) &&
                    func_ov020_021c16ac(player, slotPlayer, slot) != 0) {
                count += func_ov020_021c1484(player, cardId, slotPlayer, slot) + 1;
            }
        }
    }
    return count;
}
