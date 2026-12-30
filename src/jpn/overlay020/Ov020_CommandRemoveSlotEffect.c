#include "../game/ov020_command.h"

extern void func_ov020_021bb4ac(int player, int slot, u16 source, int removeAll);
extern void func_ov020_021bb428(int player, int slot, int effectId, int removeAll);

void Ov020_CommandRemoveSlotEffect(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int target = gOv020_CommandQueue.current.a;
    int slot = (u8)(target & 0xf);
    int kind = target >> 4;
    int effect = gOv020_CommandQueue.current.b;
    int all = gOv020_CommandQueue.current.c;

    if (kind >= 6) {
        func_ov020_021bb4ac(player, slot, effect, all);
    } else {
        func_ov020_021bb428(player, slot, (u16)effect, all);
    }
    gOv020_CommandQueue.active = 0;
}
