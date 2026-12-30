#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

int Ov020_FitsSlotBattleDamageEventMonster(Ov020Effect *effect, int player, int slot) {
    if (slot >= 5) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (effect->event == 15 && player == effect->valueBit16 && slot == effect->damage.bits.slot) {
        return 1;
    }
    return 0;
}
