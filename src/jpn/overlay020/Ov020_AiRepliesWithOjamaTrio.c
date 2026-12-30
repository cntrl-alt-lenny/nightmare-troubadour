#include "../game/ov020_effect.h"

extern int Ov020_CountFreeMonsterZonesFor(const void *unusedEffect, int player);

int Ov020_AiRepliesWithOjamaTrio(Ov020Effect *effect, Ov020Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    if (previous->targetCount != 0) {
        return 0;
    }
    return Ov020_CountFreeMonsterZonesFor(effect, 1 - effect->player) == 3;
}
