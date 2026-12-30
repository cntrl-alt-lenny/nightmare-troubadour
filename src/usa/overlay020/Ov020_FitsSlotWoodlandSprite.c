#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_HasAttachmentFromSlot(int player, int slot, int player2, int slot2);
extern int Ov020_CanSlotGoToGrave(int player, int slot);

int Ov020_FitsSlotWoodlandSprite(Ov020Effect *effect, int player, int slot) {
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (Ov020_HasAttachmentFromSlot(player, slot, effect->player, effect->slot) == 0) {
        return 0;
    }
    return Ov020_CanSlotGoToGrave(player, slot) != 0;
}
