#include "../game/ov020_core.h"
#include "../game/ov020_player.h"

static inline int max(int a, int b) {
    return a > b ? a : b;
}

void Ov020_AiGetHighestAttackAndDefense(int player, int *attack, int *defence, int faceUpOnly) {
    Ov020CardStats stats;
    int slot;

    *attack = *defence = 0;
    for (slot = 0; slot < 5; slot++) {
        if (Ov020_GetSlot(player, slot)->card.id != 0) {
            if (Ov020_GetSlot(player, slot)->faceUp != 0) {
                Ov020_ComputeCardStats(player, slot, &stats);
            } else if (faceUpOnly == 0) {
                Ov020_GetSlot(player, slot)->faceUp = 1;
                Ov020_ComputeCardStats(player, slot, &stats);
                Ov020_GetSlot(player, slot)->faceUp = 0;
            } else {
                continue;
            }
            *attack = max(*attack, stats.attack);
            *defence = max(*defence, stats.defense);
        }
    }
}
