#include "../game/ov020_command.h"

extern void func_ov020_021bb048(int player, int slot, int index, int kind, int value);

void Ov020_CommandUpdateEffectNode(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int target = gOv020_CommandQueue.current.a;

    func_ov020_021bb048(player, (u8)target, (u8)(target >> 8),
            gOv020_CommandQueue.current.b, gOv020_CommandQueue.current.c);
    gOv020_CommandQueue.active = 0;
}
