#include "../game/ov020_slot_stats.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CountRemovedMonstersExceptValue80(int player);
extern void func_ov020_021db984(int player, u16 a, int b);
extern void Ov020_QueueLoseLifePointsByEffect(int player, int amount, int byOpponent, u16 cardId);

int func_ov020_02235d0c(int player) {
    if (data_ov020_0227f9cc.scanIndex == 0) {
        data_ov020_0227f9cc.scanIndex = 5;
    }
    while (data_ov020_0227f9cc.scanIndex < 10) {
        int slot = data_ov020_0227f9cc.scanIndex;
        int id = Ov020_GetSlot(player, slot)->card.id;

        if (Ov020_IsCardActiveAt(player, slot, 0x1491) != 0) {
            int count = Ov020_CountRemovedMonstersExceptValue80(1 - player);

            if (count != 0) {
                func_ov020_021db984(player, id, slot);
                Ov020_QueueLoseLifePointsByEffect(1 - player, count * 100, 1, 0x1491);
                data_ov020_0227f9cc.scanIndex++;
                return 0;
            }
        }
        data_ov020_0227f9cc.scanIndex++;
    }
    return 1;
}
