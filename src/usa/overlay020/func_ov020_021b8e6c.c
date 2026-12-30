#include "../game/ov020_turn_view.h"

extern void Ov020_DispatchSelectedAction(void);
extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);

int func_ov020_021b8e6c(void) {
    if (data_ov020_0227fc6c.actionRunning == 0) {
        return 0;
    }
    Ov020_DispatchSelectedAction();
    if (data_ov020_0227fc6c.selectionDone == 0) {
        data_ov020_0227fc6c.actionRunning = 0;
    }
    if (data_ov020_0227fc6c.selectionDone == 0 && data_ov020_0227fc6c.phase == 2) {
        switch (data_ov020_0227fc6c.selectedAction) {
        case 3:
        case 8:
        case 9:
            Ov020_QueueSetPlayerFlag(data_ov020_0227fc6c.turnPlayer, 0x13, 1);
            break;
        }
    }
    return 1;
}
