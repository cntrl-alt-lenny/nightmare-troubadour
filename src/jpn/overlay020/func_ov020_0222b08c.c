#include "../game/ov020_effect.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_021d8c7c(int player, int idx, int flag);
extern void func_ov020_021ddd28(u32 trigger, int copy, Ov020Effect *previous);
extern void func_ov020_021ddfc0(u32 trigger, int copy);
extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);

void func_ov020_0222b08c(int activate, int reply, void *previous) {
    switch (data_ov020_0227f9cc.actionState) {
    case 0:
        data_ov020_0227f9cc.actionSlot = func_ov020_021d8c7c(
                data_ov020_0227f9cc.selectedPlayer, data_ov020_0227f9cc.selectedIndex, activate);
        data_ov020_0227f9cc.actionState++;
        return;
    case 1:
        data_ov020_0227f9cc.actionState++;
        return;
    }
    if (activate != 0) {
        if (reply != 0) {
            func_ov020_021ddd28((((u32)data_ov020_0227f9cc.selectedPlayer << 31) & 0x80000000) |
                                        ((data_ov020_0227f9cc.actionSlot << 16) & 0x1f0000) |
                                        (data_ov020_0227f9cc.selectedId & 0xffff),
                    (u16)data_ov020_0227f9cc.selectedCopy, previous);
        } else {
            func_ov020_021ddfc0((((u32)data_ov020_0227f9cc.selectedPlayer << 31) & 0x80000000) |
                                        ((data_ov020_0227f9cc.actionSlot << 16) & 0x1f0000) |
                                        (data_ov020_0227f9cc.selectedId & 0xffff),
                    (u16)data_ov020_0227f9cc.selectedCopy);
        }
    } else if (data_ov020_0227f9cc.phase == 2) {
        Ov020_QueueSetPlayerFlag(data_ov020_0227f9cc.turnPlayer, 0x13, 1);
    }
    data_ov020_0227f9cc.selectionDone = 0;
}
