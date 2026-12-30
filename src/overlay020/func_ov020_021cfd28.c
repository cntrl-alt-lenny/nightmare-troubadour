#include "game/ov020_command.h"

extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void func_ov020_021cfd28(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;

    if (gOv020_CommandQueue.step == 0) {
        Ov020_StartScreenCommand(0x3f, player, 0, 0);
        gOv020_CommandQueue.step++;
    } else {
        if (Ov020_IsScreenCommandBusy(0x3f) == 0) {
            gOv020_CommandQueue.active = 0;
        }
    }
}
