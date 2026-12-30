#include "game/ov020_player.h"
#include "game/ov020_turn_view.h"

extern int Ov020_IsCardActiveAt(int a, int b, u32 c);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern int Ov020_CountMonsters(int player);
extern void func_ov020_021d5df0(int a, int b, int c, int d, int unused);
extern void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

int func_ov020_02238364(int player) {
    while (data_ov020_0228204c.scanIndex <= 4) {
        int slot = data_ov020_0228204c.scanIndex;
        int id = Ov020_GetSlot(player, slot)->card.id;
        if (Ov020_IsCardActiveAt(player, slot, 0x1338) != 0
                && Ov020_CountMonsters(player) == 1) {
            func_ov020_021ddc08(player, id, slot);
            if (Ov020_GetSlot(player, slot)->battlePosition == 0) {
                func_ov020_021d5df0(player, slot, 0, 0, 0);
            }
            Ov020_QueueSetSlotFlag(player, slot, 0x14, 1);
            data_ov020_0228204c.scanIndex++;
            return 0;
        }
        data_ov020_0228204c.scanIndex++;
    }
    return 1;
}
