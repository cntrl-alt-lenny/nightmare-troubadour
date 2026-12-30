#include "../game/ov020_player.h"

extern int func_ov020_021c0310(int player, int slot);
extern int func_ov020_021bf8cc(int player, int slot, int mode);

int func_ov020_021c018c(int player, int slot, int mode) {
    int id = Ov020_GetSlot(player, slot)->card.id;

    if (id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->battlePosition != 0 && id != 0x12b4) {
        return 0;
    }
    if (func_ov020_021c0310(player, slot) != 0) {
        return 0;
    }
    return func_ov020_021bf8cc(player, slot, mode);
}
