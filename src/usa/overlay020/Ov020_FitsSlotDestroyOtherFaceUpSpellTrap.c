#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_IsTrapMonster(int player, int slot);

int Ov020_FitsSlotDestroyOtherFaceUpSpellTrap(Ov020Effect *unusedEffect, int player, int slot) {
    if (slot < 5 && Ov020_IsTrapMonster(player, slot) == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    return Ov020_GetSlot(player, slot)->faceUp != 0;
}
