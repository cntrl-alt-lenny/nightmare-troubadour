#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021be1c0(int player, int slot);

int Ov020_FitsSlotOwnMonsterByOwnerOrLink(Ov020Effect *effect, int player, int slot) {
    u16 id = Ov020_GetSlot(player, slot)->card.id;

    if (func_ov020_021be1c0(player, slot) == 0) {
        return 0;
    }
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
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
    return effect->player == Ov020_GetSlot(player, slot)->card.player ? 1 : 0;
}
