#include "../game/ov020_effect.h"

extern int func_ov020_021d39e8(int a, int b, int c, int d, int e);

int Ov020_TryChangePosition(Ov020Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind) {
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    return func_ov020_021d39e8(player, slot, toggleFace, minFlipKind, 0);
}
