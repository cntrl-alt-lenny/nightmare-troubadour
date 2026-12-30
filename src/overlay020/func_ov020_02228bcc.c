#include "game/ov020_player.h"

extern int Ov020_IsCardActiveAt(int a, int b, u32 c);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern void func_ov020_021d3e0c(int player, int slot, int amount);

void func_ov020_02228bcc(int player) {
    int side = 1 - player;
    int slot;

    for (slot = 5; slot < 10; slot++) {
        if (Ov020_IsCardActiveAt(side, slot, 0x159b) != 0) {
            if (((Ov020_GetSlot(side, slot)->flags >> 4) & 1) == 0) {
                if (func_ov020_021e04ec((((u32)side << 31) & 0x80000000) | 0x200000 |
                                                (((u32)slot << 16) & 0x1f0000) | 0x159b,
                            (u16)(Ov020_GetSlot(side, slot)->card.player +
                                  Ov020_GetSlot(side, slot)->card.index * 2),
                            0) != 0) {
                    Ov020_QueueSetSlotFlag(side, slot, 4, 1);
                    func_ov020_021d3e0c(side, slot, 1);
                }
            } else {
                func_ov020_021d3e0c(side, slot, 1);
            }
        }
    }
}
