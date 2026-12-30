#include "../game/ov020_effect.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_021d8e44(int player, int idx, int flag);
extern void func_ov020_021ddef0(u32 trigger, int copy, Ov020Effect *previous);
extern void func_ov020_021de188(u32 trigger, int copy);
extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);

void func_ov020_0222b314(int activate, int reply, void *previous) {
    switch (data_ov020_0227fc6c.actionState) {
    case 0:
        data_ov020_0227fc6c.actionSlot = func_ov020_021d8e44(
                data_ov020_0227fc6c.selectedPlayer, data_ov020_0227fc6c.selectedIndex, activate);
        data_ov020_0227fc6c.actionState++;
        return;
    case 1:
        data_ov020_0227fc6c.actionState++;
        return;
    }
    if (activate != 0) {
        if (reply != 0) {
            func_ov020_021ddef0((((u32)data_ov020_0227fc6c.selectedPlayer << 31) & 0x80000000) |
                                        ((data_ov020_0227fc6c.actionSlot << 16) & 0x1f0000) |
                                        (data_ov020_0227fc6c.selectedId & 0xffff),
                    (u16)data_ov020_0227fc6c.selectedCopy, previous);
        } else {
            func_ov020_021de188((((u32)data_ov020_0227fc6c.selectedPlayer << 31) & 0x80000000) |
                                        ((data_ov020_0227fc6c.actionSlot << 16) & 0x1f0000) |
                                        (data_ov020_0227fc6c.selectedId & 0xffff),
                    (u16)data_ov020_0227fc6c.selectedCopy);
        }
    } else if (data_ov020_0227fc6c.phase == 2) {
        Ov020_QueueSetPlayerFlag(data_ov020_0227fc6c.turnPlayer, 0x13, 1);
    }
    data_ov020_0227fc6c.selectionDone = 0;
}
