#include "game/ov020_player.h"

extern void Ov020_ComputeCardStats(int player, int slot, int *stats);

void func_ov020_0224839c(int player, int slot, int *stats) {
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        Ov020_GetSlot(player, slot)->faceUp = 1;
        Ov020_ComputeCardStats(player, slot, stats);
        Ov020_GetSlot(player, slot)->faceUp = 0;
    } else {
        Ov020_ComputeCardStats(player, slot, stats);
    }
}
