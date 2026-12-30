#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021be07c(int player, int slot);
extern int Card_IsToken(int id);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);

int Ov020_FitsSlotMagicalHats(Ov020Effect *effect, int player, int slot) {
    int id = Ov020_GetSlot(player, slot)->card.id;

    if (func_ov020_021be07c(player, slot) == 0) {
        return 0;
    }
    if (player != effect->player) {
        return 0;
    }
    if (slot >= 5) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if (Card_IsToken(id) != 0) {
        return 0;
    }
    return Ov020_SlotHasEffect(player, slot, effect->id) == 0 ? 1 : 0;
}
