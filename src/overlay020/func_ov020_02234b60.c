#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"
#include "game/ov020_turn_view.h"

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern void Ov020_QueueShowCardEffect(int player, int cardId);
extern void Ov020_DiscardHandCard(int player, int handIndex, int opposing);
extern int Ov020_SendSlotToGraveBySourceCardId(int player, int slot, int opposingEffect, unsigned short sourceCardId);

int func_ov020_02234b60(int turnPlayer) {
    while (data_ov020_0228204c.scanIndex < 2) {
        int player = turnPlayer ^ data_ov020_0228204c.scanIndex;

        if (Ov020_SlotHasEffect(player, 0xb, 0x1379)) {
            int i;

            for (i = gOv020_HandCounts[player & 1].value - 1; i >= 0; i--) {
                if (Ov020_SlotHasEffectValue(player, 0xb, 0x1379,
                            gOv020_Duel.players[player & 1].hand[i].player
                                    + gOv020_Duel.players[player & 1].hand[i].index * 2)) {
                    Ov020_QueueShowCardEffect(player, 0x1379);
                    Ov020_DiscardHandCard(player, i, 0);
                }
            }
            for (i = 5; i <= 10; i++) {
                if (Ov020_GetSlot(player, i)->card.id != 0 && Ov020_GetSlot(player, i)->faceUp == 0) {
                    if (Ov020_SlotHasEffectValue(player, 0xb, 0x1379,
                                Ov020_GetSlot(player, i)->card.player
                                        + Ov020_GetSlot(player, i)->card.index * 2)) {
                        Ov020_QueueShowCardEffect(player, 0x1379);
                        Ov020_SendSlotToGraveBySourceCardId(player, i, 0, 0x1379);
                    }
                }
            }
            data_ov020_0228204c.scanIndex++;
            return 0;
        }
        data_ov020_0228204c.scanIndex++;
    }
    return 1;
}
