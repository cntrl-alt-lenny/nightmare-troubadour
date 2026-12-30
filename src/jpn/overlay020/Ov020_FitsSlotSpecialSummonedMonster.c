#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

int Ov020_FitsSlotSpecialSummonedMonster(Ov020Effect *effect, int player, int slot) {
    u16 id = Ov020_GetSlot(player, slot)->card.id;

    if (slot >= 5) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    return (Ov020_GetSlot(player, slot)->flags >> 3) & 1;
}
