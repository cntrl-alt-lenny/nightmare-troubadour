#include "game/ov020_command.h"

extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);

void func_ov020_021cce84(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;

    Ov020_StartScreenCommand(7, player, gOv020_CommandQueue.current.a, gOv020_CommandQueue.current.b);
    gOv020_CommandQueue.active = 0;
}
