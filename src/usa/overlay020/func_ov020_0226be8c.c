#include "../game/ov020_status.h"

void func_ov020_0226be8c(Ov020DuelStatus *status, int player, int target) {
    status->remaining[player] = target - status->lifePoints[player];
    status->changeMode = 5;
    status->changeTimer = 0x80;
}
