#include "game/ov020_effect.h"

extern int func_ov020_021e78d0(Ov020Effect *effect, int player, int slot);
extern int func_ov020_021c0274(int player, int slot);

int Ov020_FitsSlotEquipTarget(Ov020Effect *effect, int player, int slot) {
    if (func_ov020_021e78d0(effect, player, slot) != 1) {
        return 0;
    }
    return func_ov020_021c0274(player, slot) != 0;
}
