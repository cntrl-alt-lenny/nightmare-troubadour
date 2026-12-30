#include "../game/ov020_effect.h"

extern u16 func_ov020_021ba4e0(int player, int slot, int requireActive);

int func_ov020_021e6538(Ov020Effect *effect, int player, int slot) {
    int key = func_ov020_021ba4e0(player, slot, 1);

    if (key == 0xffff || key == (u16)((u8)effect->player | ((u8)effect->slot << 8))) {
        return 1;
    }
    return 0;
}
