#include "../game/ov020_core.h"
#include "../game/ov020_player.h"

void func_ov020_02245fb4(int player, int slot, Ov020CardStats *stats) {
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        Ov020_GetSlot(player, slot)->faceUp = 1;
        Ov020_ComputeCardStats(player, slot, stats);
        Ov020_GetSlot(player, slot)->faceUp = 0;
    } else {
        Ov020_ComputeCardStats(player, slot, stats);
    }
}
