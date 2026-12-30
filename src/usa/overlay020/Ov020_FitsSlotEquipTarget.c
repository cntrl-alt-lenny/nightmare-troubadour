#include "../game/ov020_effect.h"

extern int func_ov020_021e5804(Ov020Effect *effect, int player, int slot);
extern int func_ov020_021be1c0(int player, int slot);

int Ov020_FitsSlotEquipTarget(Ov020Effect *effect, int player, int slot) {
    if (func_ov020_021e5804(effect, player, slot) != 1) {
        return 0;
    }
    return func_ov020_021be1c0(player, slot) != 0;
}
