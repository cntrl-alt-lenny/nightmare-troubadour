#include "game/ov020_player.h"
#include "game/ov020_turn_view.h"

extern int Ov020_IsCardActiveAt(int a, int b, u32 c);
extern int Ov020_CountRemovedMonstersExceptValue80(int player);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern void Ov020_QueueLoseLifePointsByEffect(int player, int amount, int byOpponent, u16 cardId);

int func_ov020_022380f4(int player) {
    if (data_ov020_0228204c.scanIndex == 0) {
        data_ov020_0228204c.scanIndex = 5;
    }
    while (data_ov020_0228204c.scanIndex < 10) {
        int slot = data_ov020_0228204c.scanIndex;
        int id = Ov020_GetSlot(player, slot)->card.id;

        if (Ov020_IsCardActiveAt(player, slot, 0x1491) != 0) {
            int count = Ov020_CountRemovedMonstersExceptValue80(1 - player);

            if (count != 0) {
                func_ov020_021ddc08(player, id, slot);
                Ov020_QueueLoseLifePointsByEffect(1 - player, count * 100, 1, 0x1491);
                data_ov020_0228204c.scanIndex++;
                return 0;
            }
        }
        data_ov020_0228204c.scanIndex++;
    }
    return 1;
}
