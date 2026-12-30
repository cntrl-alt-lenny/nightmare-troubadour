#include "game/ov020_shared.h"

extern Ov020DuelView data_ov020_0228204c;
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

int func_ov020_02238738(void) {
    int player = data_ov020_0228204c.turnPlayer;
    switch (data_ov020_0228204c.stepState) {
    case 0:
        Ov020_QueueCommand((player ? 0x8000 : 0) | 3, 0, 0, 0);
        data_ov020_0228204c.stepState++;
        return 0;
    case 1:
        if (data_ov020_0228204c.unk9C4 != 0) {
            Ov020_QueueCommand((player ? 0x8000 : 0) | 0x22, 1, 0, 0);
        } else {
            Ov020_QueueCommand((player ? 0x8000 : 0) | 4, 0, 0, 0);
        }
        data_ov020_0228204c.stepState++;
        return 0;
    }
    return 0;
}
