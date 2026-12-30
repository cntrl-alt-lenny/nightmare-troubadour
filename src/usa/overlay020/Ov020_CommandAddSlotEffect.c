#include "../game/ov020_command.h"

extern void func_ov020_021bb6c0(int player, int slot, int kind, int effect, int value);

void Ov020_CommandAddSlotEffect(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int target = gOv020_CommandQueue.current.a;
    int effect = gOv020_CommandQueue.current.b;
    int value = gOv020_CommandQueue.current.c;
    int slot = (u8)(target & 0xf);
    int kind = target >> 4;

    func_ov020_021bb6c0(player, slot, kind, effect, value);
    gOv020_CommandQueue.active = 0;
}
