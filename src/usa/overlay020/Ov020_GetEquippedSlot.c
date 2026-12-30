#include "game/ov020_areas.h"
#include "../game/ov020_effects.h"
#include "../game/ov020_slot_effects.h"

int Ov020_GetEquippedSlot(int player, int slot) {
    Ov020Slot *source = Ov020_GetSlot(player, slot);
    int targetPlayer, targetSlot;

    if (source->card.id == 0) {
        return NO_LINK;
    }

    for (targetPlayer = 0; targetPlayer < 2; targetPlayer++) {
        for (targetSlot = 0; targetSlot <= FIELD_SLOT; targetSlot++) {
            if (Ov020_GetSlotLinkKind(targetPlayer, targetSlot, player, slot) != 0) {
                return (unsigned short)((unsigned char)targetPlayer |
                                        ((unsigned char)targetSlot << 8));
            }
        }
    }
    return NO_LINK;
}
