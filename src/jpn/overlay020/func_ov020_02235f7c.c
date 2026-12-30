#include "../game/ov020_slot_stats.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern void func_ov020_021db984(int player, u16 a, int b);
extern int func_ov020_021c1c68(int player);
extern void func_ov020_021d3b6c(int a, int b, int c, int d, int unused);
extern void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

int func_ov020_02235f7c(int player) {
    while (data_ov020_0227f9cc.scanIndex <= 4) {
        int slot = data_ov020_0227f9cc.scanIndex;
        int id = Ov020_GetSlot(player, slot)->card.id;
        if (Ov020_IsCardActiveAt(player, slot, 0x1338) != 0
                && func_ov020_021c1c68(player) == 1) {
            func_ov020_021db984(player, id, slot);
            if (Ov020_GetSlot(player, slot)->battlePosition == 0) {
                func_ov020_021d3b6c(player, slot, 0, 0, 0);
            }
            Ov020_QueueSetSlotFlag(player, slot, 0x14, 1);
            data_ov020_0227f9cc.scanIndex++;
            return 0;
        }
        data_ov020_0227f9cc.scanIndex++;
    }
    return 1;
}
