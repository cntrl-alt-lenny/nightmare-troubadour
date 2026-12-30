#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Card_IsSpirit(int id);

int Ov020_FitsSlotCorpseOfYataGarasu(Ov020Effect *effect, int player, int slot) {
    if (effect->player == player) {
        return 0;
    }
    if (slot > 4) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    return Card_IsSpirit(Ov020_GetSlot(player, slot)->card.id) != 0;
}
