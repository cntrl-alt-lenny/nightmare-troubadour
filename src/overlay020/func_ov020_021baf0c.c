#include "game/ov020_shared.h"

extern Ov020DuelView data_ov020_0228204c;

extern void func_ov020_021bafa8(void);
extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);

int func_ov020_021baf0c(void) {
    if (data_ov020_0228204c.actionRunning == 0) {
        return 0;
    }
    func_ov020_021bafa8();
    if (data_ov020_0228204c.selectionDone == 0) {
        data_ov020_0228204c.actionRunning = 0;
    }
    if (data_ov020_0228204c.selectionDone == 0 && data_ov020_0228204c.phase == 2) {
        switch (data_ov020_0228204c.unkA20) {
        case 3:
        case 8:
        case 9:
            Ov020_QueueSetPlayerFlag(data_ov020_0228204c.turnPlayer, 0x13, 1);
            break;
        }
    }
    return 1;
}
