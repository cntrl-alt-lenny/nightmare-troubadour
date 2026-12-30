#include "../game/ov020_player.h"

extern int func_0202a650(int id);
extern int Ov020_GetEquippedSlot(int player, int slot);

int func_ov020_021bb9f0(int player, int slot) {
    if (func_0202a650(Ov020_GetSlot(player, slot)->card.id) != 0) {
        if (Ov020_GetSlot(player, slot)->card.id == 0x14ac) {
            if (slot > 4) {
                return 0;
            }
            if (Ov020_GetEquippedSlot(player, slot) == 0xffff) {
                return 0;
            }
        }
        return Ov020_GetSlot(player, slot)->counter;
    }
    return 0;
}
