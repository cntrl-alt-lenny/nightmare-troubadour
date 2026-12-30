#include "../game/ov020_player.h"

extern int func_ov020_021c43b8(int player, int slot);

int func_ov020_021c0f80(int player) {
    int slot;

    for (slot = 0; slot < 5; slot++) {
        if (Ov020_GetSlot(player, slot)->card.id != 0 &&
                Ov020_GetSlot(player, slot)->faceUp != 0) {
            int kind;

            if (Ov020_GetSlot(player, slot)->card.id == 0x18c7) {
                return 0;
            }
            kind = func_ov020_021c43b8(player, slot);
            if (kind != 3 && kind != 4 && kind != 5) {
                return 0;
            }
        }
    }
    return 1;
}
