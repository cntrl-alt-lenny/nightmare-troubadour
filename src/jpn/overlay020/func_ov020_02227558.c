#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern void Ov020_QueueSetSlotCounter(int player, int slot, int value);
extern void func_ov020_021db984(int player, u16 a, int b);
extern void Ov020_QueueLoseLifePointsByEffect(int player, int amount, int byOpponent, u16 cardId);

int func_ov020_02227558(void) {
    int changed = 0;
    int player, slot, i, amount, other;
    int id;

    for (i = 0; i < 2; i++) {
        player = data_ov020_0227f9cc.turnPlayer ^ i;
        other = 1 - player;
        for (slot = 0; slot <= 4; slot++) {
            id = Ov020_GetSlot(player, slot)->card.id;
            amount = Ov020_GetSlot(player, slot)->counter;
            if (id == 0x144d && amount != 0) {
                Ov020_QueueSetSlotCounter(player, slot, 0);
                if (~((Ov020_GetSlot(player, slot)->flags >> 1) & 1) &
                        (Ov020_GetSlot(player, slot)->faceUp &
                         ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1))) {
                    func_ov020_021db984(player, id, slot);
                    /* The outer loop counter is reused here, as in the original. */
                    for (i = 0; i < amount; i++) {
                        Ov020_QueueLoseLifePointsByEffect(other, 500, 1, 0x144d);
                    }
                    changed = 1;
                }
            }
        }
    }
    return changed;
}
