#include "game/ov020_player.h"

extern void Ov020_ComputeCardStats(int player, int slot, int *stats);

static inline int max(int a, int b) {
    return a > b ? a : b;
}

void Ov020_AiGetHighestAttackAndDefense(int player, int *attack, int *defence, int faceUpOnly) {
    int stats[7];
    int slot;

    *attack = *defence = 0;
    for (slot = 0; slot < 5; slot++) {
        if (Ov020_GetSlot(player, slot)->card.id != 0) {
            if (Ov020_GetSlot(player, slot)->faceUp != 0) {
                Ov020_ComputeCardStats(player, slot, stats);
            } else if (faceUpOnly == 0) {
                Ov020_GetSlot(player, slot)->faceUp = 1;
                Ov020_ComputeCardStats(player, slot, stats);
                Ov020_GetSlot(player, slot)->faceUp = 0;
            } else {
                continue;
            }
            *attack = max(*attack, stats[4]);
            *defence = max(*defence, stats[5]);
        }
    }
}
