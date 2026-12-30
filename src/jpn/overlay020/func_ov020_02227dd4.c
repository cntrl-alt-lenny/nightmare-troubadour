#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern void Ov020_QueueSetSlotCounter(int player, int slot, int value);
extern void func_ov020_021db984(int player, u16 a, int b);
extern void Ov020_QueueLoseLifePointsByEffect(int player, int amount, int byOpponent, u16 cardId);

int func_ov020_02227dd4(void) {
    int changed = 0;
    int pass, player, slot, id, affectedPlayer;

    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0227f9cc.turnPlayer ^ pass;
        for (slot = 5; slot < 10; slot++) {
            id = Ov020_GetSlot(player, slot)->card.id;
            if (id == 0x1361 && Ov020_GetSlot(player, slot)->counter != 0) {
                Ov020_QueueSetSlotCounter(player, slot, 0);
                if (~((Ov020_GetSlot(player, slot)->flags >> 1) & 1) &
                        (Ov020_GetSlot(player, slot)->faceUp &
                         ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1))) {
                    affectedPlayer = data_ov020_0227f9cc.turnPlayer;
                    func_ov020_021db984(player, id, slot);
                    Ov020_QueueLoseLifePointsByEffect(affectedPlayer,
                            ((Ov020_GetSlot(player, slot)->counter >> (affectedPlayer * 8)) & 0xff) * 300,
                            affectedPlayer != player, 0x1361);
                    affectedPlayer ^= 1;
                    Ov020_QueueLoseLifePointsByEffect(affectedPlayer,
                            ((Ov020_GetSlot(player, slot)->counter >> (affectedPlayer * 8)) & 0xff) * 300,
                            affectedPlayer != player, 0x1361);
                    changed = 1;
                }
            }
        }
    }
    return changed;
}
