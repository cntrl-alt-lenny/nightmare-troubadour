#include "game/ov020_player.h"
#include "game/ov020_turn_view.h"

typedef union {
    struct {
        u32 unk0 : 8;
        u32 unk0_8 : 1;
        u32 unk0_9 : 23;
    } bits;
    int raw;
} UnkDetail;

extern void Ov020_QueueSetSlotCounter(int player, int slot, int value);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);

int func_ov020_02229d08(void) {
    int changed = 0;
    int pass, player, slot;
    u32 id;
    u16 count;

    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0228204c.turnPlayer ^ pass;
        for (slot = 5; slot < 10; slot++) {
            id = Ov020_GetSlot(player, slot)->card.id;
            count = Ov020_GetSlot(player, slot)->counter;
            if (id == 0x1403 && count != 0) {
                Ov020_QueueSetSlotCounter(player, slot, 0);
                if (~((Ov020_GetSlot(player, slot)->flags >> 1) & 1) &
                        (Ov020_GetSlot(player, slot)->faceUp &
                         ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1))) {
                    UnkDetail detail;

                    detail.bits.unk0_8 = player;
                    detail.bits.unk0 = count;
                    func_ov020_021e04ec(
                            (((unsigned int)player << 31) & 0x80000000) | 0x10200000 | (((u32)slot << 16) & 0x1f0000) | (id & 0xffff),
                            (u16)(Ov020_GetSlot(player, slot)->card.player +
                                  Ov020_GetSlot(player, slot)->card.index * 2),
                            detail.raw);
                    changed = 1;
                }
            }
        }
    }
    return changed;
}
