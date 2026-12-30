#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Card_IsToken(int id);
extern int func_ov020_021be07c(int player, int slot);

int Ov020_FitsSlotTurnMonsterFaceDown(Ov020Effect *effect, int player, int slot) {
    u32 id = Ov020_GetSlot(player, slot)->card.id;

    if (slot >= 5) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    if (Card_IsToken(id) != 0) {
        return 0;
    }
    if (func_ov020_021be07c(player, slot) == 0) {
        return 0;
    }
    return Ov020_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
