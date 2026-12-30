#include "../game/ov020_slot_stats.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern void func_ov020_021dbb4c(int player, u16 a, int b);
extern void Ov020_QueueLoseLifePointsByEffect(int player, int amount, int byOpponent, u16 cardId);

int func_ov020_02235e98(int player) {
    while (data_ov020_0227fc6c.scanIndex < 10) {
        int side = player ^ (data_ov020_0227fc6c.scanIndex / 5);
        int slot = data_ov020_0227fc6c.scanIndex % 5 + 5;
        int id = Ov020_GetSlot(side, slot)->card.id;

        if (Ov020_IsCardActiveAt(side, slot, 0x1406) != 0) {
            func_ov020_021dbb4c(side, id, slot);
            Ov020_QueueLoseLifePointsByEffect(player, 500, player != side, 0x1406);
            data_ov020_0227fc6c.scanIndex++;
            return 0;
        }
        data_ov020_0227fc6c.scanIndex++;
    }
    return 1;
}
