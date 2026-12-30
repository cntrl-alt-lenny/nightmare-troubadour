#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Card_IsToken(int id);

int Ov020_FitsSlotAffectedToken(Ov020Effect *effect, int player, int slot) {
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (Card_IsToken(Ov020_GetSlot(player, slot)->card.id) == 0) {
        return 0;
    }
    return Ov020_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
