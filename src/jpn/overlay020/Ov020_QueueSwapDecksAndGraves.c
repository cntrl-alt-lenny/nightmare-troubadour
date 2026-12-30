#include "../game/ov020_duel.h"
#include "../game/ov020_turn_view.h"

extern int Card_GetFrame(int id);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern void Ov020_QueueDeckShuffle(int player);

void Ov020_QueueSwapDecksAndGraves(void) {
    int i;
    int j;
    int player;
    u32 n;

    for (i = 0; i < 2; i++) {
        player = (data_ov020_0227f9cc.turnPlayer ^ i) & 1;

        for (n = 0; n < gOv020_Duel.players[player].graveCount; n++) {
            if (Card_GetFrame(gOv020_Duel.players[player].grave[n].id) == 2) {
                Ov020_QueueCommand(0x3e,
                        player | 0x1c |
                                (u8)(gOv020_Duel.players[player].grave[n].player +
                                        gOv020_Duel.players[player].grave[n].index * 2) << 6,
                        player | 0x58, 0);
            }
        }
    }
    for (j = 0; j < 2; j++) {
        player = data_ov020_0227f9cc.turnPlayer ^ j;

        for (n = 0; n < gOv020_Duel.players[player & 1].deckCount; n++) {
            if (gOv020_Duel.players[player & 1].deck[n].id == 0x12a1 &&
                    Ov020_SlotHasEffectValue(player, 11, 0x12a1,
                            gOv020_Duel.players[player & 1].deck[n].player +
                                    gOv020_Duel.players[player & 1].deck[n].index * 2)) {
                Ov020_QueueCommand(0x3e,
                        (player & 1) | 0x1a |
                                (u8)(gOv020_Duel.players[player & 1].deck[n].player +
                                        gOv020_Duel.players[player & 1].deck[n].index * 2) << 6,
                        ((1 - player) & 1) | 0x5a, 0);
            }
        }
    }
    Ov020_QueueCommand(0x59, 0, 0, 0);
    Ov020_QueueDeckShuffle(data_ov020_0227f9cc.turnPlayer);
    Ov020_QueueDeckShuffle(1 - data_ov020_0227f9cc.turnPlayer);
}
