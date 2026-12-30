#include "../game/ov020_battle.h"

extern int func_ov020_021be07c(int player, int slot);
/* Defined with (int player, int slot), but this caller also passes the card id in r2:
 * the parameter list is left empty because the two do not agree. */
extern int Ov020_CanChangeControl(int player, int slot, int unused);

int Ov020_FitsSlotMagicArmShield(Ov020Effect *effect, int player, int slot) {
    if (slot >= 5) {
        return 0;
    }
    if (effect->player == player) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (func_ov020_021be07c(player, slot) == 0) {
        return 0;
    }
    if (gOv020_Battle.player == player && gOv020_Battle.slot == slot) {
        return 0;
    }
    if (Ov020_CanChangeControl(player, slot, effect->id) == 0) {
        return 0;
    }
    return 1;
}
