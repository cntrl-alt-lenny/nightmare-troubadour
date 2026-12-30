#include "../game/ov020_battle.h"
#include "../game/ov020_command.h"

extern void func_ov020_021c7f98(int player, int slot, int bit, int enabled);

void Ov020_CommandSetSlotFlag(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int slot = (short)gOv020_CommandQueue.current.a;
    int bit = gOv020_CommandQueue.current.b; /* Flag index from 0 to 31. */
    int enabled = gOv020_CommandQueue.current.c;

    if (slot < 0) {
        if (player == gOv020_Battle.player && slot + 5 == gOv020_Battle.slot) {
            if (enabled != 0) {
                gOv020_Battle.savedSlots[0].flags |= 1u << bit;
            } else {
                gOv020_Battle.savedSlots[0].flags &= ~(1u << bit);
            }
        }
        if (player == gOv020_Battle.other && slot + 5 == gOv020_Battle.otherSlot) {
            if (enabled != 0) {
                gOv020_Battle.savedSlots[1].flags |= 1u << bit;
            } else {
                gOv020_Battle.savedSlots[1].flags &= ~(1u << bit);
            }
        }
    } else {
        func_ov020_021c7f98(player, slot, bit, enabled);
    }
    gOv020_CommandQueue.active = 0;
}
