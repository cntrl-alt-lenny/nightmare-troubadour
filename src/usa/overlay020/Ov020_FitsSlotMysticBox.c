#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021be1c0(int player, int slot);
extern int Ov020_CanChangeControl(int player, int slot, int unused);

int Ov020_FitsSlotMysticBox(Ov020Effect *effect, int player, int slot) {
    if (slot >= 5) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (func_ov020_021be1c0(player, slot) == 0) {
        return 0;
    }
    if (player == effect->player) {
        if (Ov020_CanChangeControl(player, slot, effect->id) == 0) {
            return 0;
        }
    } else {
        if (Ov020_CanEffectDestroySlot(effect, player, slot, 1) == 0) {
            return 0;
        }
    }
    return 1;
}
