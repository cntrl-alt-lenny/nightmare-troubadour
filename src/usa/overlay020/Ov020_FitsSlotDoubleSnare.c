#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_02029d6c(int id);
extern int Card_IsMonster(int id);
extern int func_ov020_021be1c0(int player, int slot);

int Ov020_FitsSlotDoubleSnare(Ov020Effect *effect, int player, int slot) {
    int id = Ov020_GetSlot(player, slot)->card.id;

    if (id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    if (func_02029d6c(id) == 0) {
        return 0;
    }
    if (Card_IsMonster(id) != 0) {
        if (slot >= 5) {
            return 0;
        }
    } else if (slot < 5) {
        return 0;
    }
    if (func_ov020_021be1c0(player, slot) == 0) {
        return 0;
    }
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    return Ov020_CanEffectDestroySlot(effect, player, slot, 0) != 0;
}
