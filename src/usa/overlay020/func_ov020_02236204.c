#include "../game/ov020_slot_stats.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern void func_ov020_021dbb4c(int player, u16 a, int b);
extern int Ov020_CountMonsters(int player);
extern void func_ov020_021d3d34(int a, int b, int c, int d, int unused);
extern void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

int func_ov020_02236204(int player) {
    while (data_ov020_0227fc6c.scanIndex <= 4) {
        int slot = data_ov020_0227fc6c.scanIndex;
        int id = Ov020_GetSlot(player, slot)->card.id;
        if (Ov020_IsCardActiveAt(player, slot, 0x1338) != 0
                && Ov020_CountMonsters(player) == 1) {
            func_ov020_021dbb4c(player, id, slot);
            if (Ov020_GetSlot(player, slot)->battlePosition == 0) {
                func_ov020_021d3d34(player, slot, 0, 0, 0);
            }
            Ov020_QueueSetSlotFlag(player, slot, 0x14, 1);
            data_ov020_0227fc6c.scanIndex++;
            return 0;
        }
        data_ov020_0227fc6c.scanIndex++;
    }
    return 1;
}
