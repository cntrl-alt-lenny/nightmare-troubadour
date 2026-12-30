#include "game/ov020_player.h"

extern int func_ov020_021c45c8(int player, int cardId);
extern void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern void Ov020_QueueSetSlotCounter(int player, int slot, int value);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern void func_ov020_021d3e0c(int player, int slot, int amount);

void func_ov020_0222a444(int player) {
    int slot;
    int id;

    if (func_ov020_021c45c8(player, 0x1354) == 0) {
        return;
    }
    for (slot = 5; slot <= 10; slot++) {
        id = Ov020_GetSlot(player, slot)->card.id;
        if (id == 0x1354) {
            if (~((Ov020_GetSlot(player, slot)->flags >> 1) & 1) &
                    (Ov020_GetSlot(player, slot)->faceUp &
                     ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1))) {
                if (!((Ov020_GetSlot(player, slot)->flags >> 4) & 1)) {
                    Ov020_QueueSetSlotFlag(player, slot, 4, 1);
                    Ov020_QueueSetSlotCounter(player, slot, 0);
                    func_ov020_021e04ec(
                            (((unsigned int)player << 31) & 0x80000000) | 0x3a200000 | (((u32)slot << 16) & 0x1f0000) | (id & 0xffff),
                            (u16)(Ov020_GetSlot(player, slot)->card.player +
                                  Ov020_GetSlot(player, slot)->card.index * 2),
                            (u16)(player & 0xff));
                } else {
                    func_ov020_021d3e0c(player, slot, 1);
                }
            }
        }
    }
}
