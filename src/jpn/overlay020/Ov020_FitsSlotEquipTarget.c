#include "../game/ov020_effect.h"

extern int func_ov020_021e560c(Ov020Effect *effect, int player, int slot);
extern int func_ov020_021be07c(int player, int slot);

int Ov020_FitsSlotEquipTarget(Ov020Effect *effect, int player, int slot) {
    if (func_ov020_021e560c(effect, player, slot) != 1) {
        return 0;
    }
    return func_ov020_021be07c(player, slot) != 0;
}
