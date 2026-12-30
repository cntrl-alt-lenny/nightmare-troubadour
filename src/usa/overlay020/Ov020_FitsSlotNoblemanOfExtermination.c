#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_IsTrapMonster(int player, int slot);

int Ov020_FitsSlotNoblemanOfExtermination(Ov020Effect *effect, int player, int slot) {
    if (slot < 5) {
        if (Ov020_IsTrapMonster(player, slot) == 0) {
            return 0;
        }
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (effect->copy == Ov020_GetSlot(player, slot)->card.player + Ov020_GetSlot(player, slot)->card.index * 2) {
        return 0;
    }
    return Ov020_GetSlot(player, slot)->faceUp == 0;
}
