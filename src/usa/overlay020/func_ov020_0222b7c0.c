#include "../game/ov020_player.h"

extern void Ov020_QueueRemoveLinksFromSlotToMonsters(int sourcePlayer, int sourceSlot);
extern int Ov020_IsLastTurnBattle(void);
extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);

int func_ov020_0222b7c0(int turnPlayer) {
    int player;
    int slot;

    for (player = 0; player < 2; player++) {
        for (slot = 5; slot < 10; slot++) {
            if (Ov020_GetSlot(player, slot)->card.id == 0x13f9) {
                Ov020_QueueRemoveLinksFromSlotToMonsters(player, slot);
            }
        }
    }
    if (Ov020_IsLastTurnBattle() == 0) {
        Ov020_QueueSetPlayerFlag(turnPlayer, 0x12, 1);
    }
    return 1;
}
