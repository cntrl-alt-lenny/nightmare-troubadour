#include "../game/ov020_battle.h"

extern int func_ov020_021be1c0(int player, int slot);

int func_ov020_021f0528(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (effect->event != 0x12) {
        return 0;
    }
    if (gOv020_Battle.player != 1 - effect->player) {
        return 0;
    }
    return func_ov020_021be1c0(gOv020_Battle.player, gOv020_Battle.slot) != 0;
}
