#include "../game/ov020_battle.h"

extern int func_ov020_021c1c68(int player);
extern int Ov020_CountFreeMonsterZonesFor(const void *unusedEffect, int player);

int Ov020_CanActivateMagicArmShield(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (effect->event != 0x12) {
        return 0;
    }
    if (gOv020_Battle.player == effect->player) {
        return 0;
    }
    if (func_ov020_021c1c68(effect->player) == 0) {
        return 0;
    }
    return Ov020_CountFreeMonsterZonesFor(effect, effect->player) != 0;
}
