#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_TryChangePosition(Ov020Effect *effect, int player, int slot, int toggleFace, int minFlipKind);

int Ov020_ResolveBlockAttack(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int location;

    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, &location) != 0) {
        int player = (u8)location;
        int slot = (u8)((u16)location >> 8);

        if (Ov020_GetSlot(player, slot)->battlePosition == 0) {
            Ov020_TryChangePosition(effect, player, slot, 0, 0);
        }
    }
    return 0;
}
