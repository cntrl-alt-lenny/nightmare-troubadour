#include "../game/ov020_turn_view.h"

int Ov020_IsTargetPicked(void) {
    if (data_ov020_0227fc6c.selectionDone != 0 && data_ov020_0227fc6c.selectedAction == 0xb) {
        return 1;
    }
    return 0;
}
