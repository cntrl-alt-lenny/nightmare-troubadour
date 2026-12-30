#include "game/ov020_effect.h"
#include "game/ov020_turn_view.h"

extern int func_ov020_021daf00(int player, int idx, int flag);
extern void func_ov020_021dffbc(u32 trigger, int copy, Ov020Effect *previous);
extern void func_ov020_021e0254(u32 trigger, int copy);
extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);

void func_ov020_0222d474(int activate, int reply, void *previous) {
    switch (data_ov020_0228204c.actionState) {
    case 0:
        data_ov020_0228204c.actionSlot = func_ov020_021daf00(
                data_ov020_0228204c.selectedPlayer, data_ov020_0228204c.selectedIndex, activate);
        data_ov020_0228204c.actionState++;
        return;
    case 1:
        data_ov020_0228204c.actionState++;
        return;
    }
    if (activate != 0) {
        if (reply != 0) {
            func_ov020_021dffbc((((u32)data_ov020_0228204c.selectedPlayer << 31) & 0x80000000) |
                                        ((data_ov020_0228204c.actionSlot << 16) & 0x1f0000) |
                                        (data_ov020_0228204c.selectedId & 0xffff),
                    (u16)data_ov020_0228204c.selectedCopy, previous);
        } else {
            func_ov020_021e0254((((u32)data_ov020_0228204c.selectedPlayer << 31) & 0x80000000) |
                                        ((data_ov020_0228204c.actionSlot << 16) & 0x1f0000) |
                                        (data_ov020_0228204c.selectedId & 0xffff),
                    (u16)data_ov020_0228204c.selectedCopy);
        }
    } else if (data_ov020_0228204c.phase == 2) {
        Ov020_QueueSetPlayerFlag(data_ov020_0228204c.turnPlayer, 0x13, 1);
    }
    data_ov020_0228204c.selectionDone = 0;
}
