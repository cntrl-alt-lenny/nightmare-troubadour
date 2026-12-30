#include "game/ov020_command.h"
#include "game/ov020_shared.h"

extern Ov020DuelView data_ov020_0228204c;
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);

void func_ov020_021d02a0(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;

    data_ov020_0228204c.turnPlayer ^= 1;
    data_ov020_0228204c.turnCount += 1;
    data_ov020_0228204c.unk9DC = 0;
    data_ov020_0228204c.stepState = 0;
    data_ov020_0228204c.phase = 7;
    Ov020_StartScreenCommand(5, 1 - player, 0, 0);
    gOv020_CommandQueue.active = 0;
}
