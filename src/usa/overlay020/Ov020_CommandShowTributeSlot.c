#include "../game/ov020_command.h"

extern int func_ov020_02255320(int kind, int a, int b, int c);

void Ov020_CommandShowTributeSlot(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;

    func_ov020_02255320(0x28, player, gOv020_CommandQueue.current.a, 0);
    gOv020_CommandQueue.active = 0;
}
