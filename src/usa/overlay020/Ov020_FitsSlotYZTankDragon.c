#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021be1c0(int player, int slot);

int Ov020_FitsSlotYZTankDragon(Ov020Effect *effect, int player, int slot) {
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if (slot > 4) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp != 0) {
        return 0;
    }
    return func_ov020_021be1c0(player, slot) != 0;
}
