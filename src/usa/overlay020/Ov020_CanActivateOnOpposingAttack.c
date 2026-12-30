#include "../game/ov020_battle.h"

int Ov020_CanActivateOnOpposingAttack(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (effect->event != 0x12) {
        return 0;
    }
    return gOv020_Battle.player != effect->player;
}
