#include "../game/ov020_effect.h"

extern int Ov020_GetEquippedSlot(int player, int slot);
extern int Ov020_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);

int Ov020_AiShouldChangeEquipState(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i;

    if (effect->slot >= 5) {
        if (effect->player == (Ov020_GetEquippedSlot(effect->player, effect->slot) & 0xff)) {
            return 0;
        }
    } else {
        for (i = 0; i <= 10; i++) {
            if (Ov020_GetSlotLinkKind(effect->player, effect->slot, effect->player, i) != 0) {
                return 0;
            }
        }
    }
    return 1;
}
