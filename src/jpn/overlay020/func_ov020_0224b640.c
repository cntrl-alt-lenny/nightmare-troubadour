#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_CanActivateSlotAgainstEffect(int player, int slotPlayer, int slot, Ov020Effect *other);

int func_ov020_0224b640(int player, int targetId) {
    int i;

    for (i = 5; i < 10; i++) {
        if (Ov020_GetSlot(player, i)->card.id != 0 &&
            Ov020_GetSlot(player, i)->card.id == targetId) {
            if (Ov020_CanActivateSlotAgainstEffect(player, player, i, 0) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
