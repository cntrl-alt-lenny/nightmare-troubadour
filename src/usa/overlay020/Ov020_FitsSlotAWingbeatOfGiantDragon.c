#include "../game/ov020_target_slot.h"

int Ov020_FitsSlotAWingbeatOfGiantDragon(Ov020Effect *effect, int player, int slot) {
    if (effect->targets[1]) {
        return Ov020_FitsSlotOtherSpellTrap(effect, player, slot);
    } else {
        return Ov020_FitsSlotOwnFaceUpGroupEffect(effect, player, slot);
    }
}
