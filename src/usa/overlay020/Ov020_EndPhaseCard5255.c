#include "../game/ov020_end_phase.h"
#include "../game/ov020_events.h"

int Ov020_EndPhaseCard5255(int turnPlayer) {
    return func_ov020_02233804(1 - turnPlayer, 0x1487);
}
