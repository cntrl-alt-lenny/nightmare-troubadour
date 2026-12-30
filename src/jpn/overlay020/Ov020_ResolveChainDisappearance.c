#include "../game/ov020_duel.h"
#include "../game/ov020_queue_moves.h"
#include "../game/ov020_turn_view.h"

extern void Ov020_BeginEventGroup(void);
extern int Ov020_RemoveSlotsFromPlay(Ov020Effect *effect, int mask, int flags);
extern int Card_HasSameName(int first, int second);
extern void func_ov020_021d98c4(int player, int cardId, int all, int opposing);
extern int Card_IsFusion(int id);
extern void Ov020_EndEventGroup(void);
extern void Ov020_QueueWait(int threshold);

int Ov020_ResolveChainDisappearance(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player, slot, i;
    int handIndex;
    int shuffle = 0;
    int other = 1 - effect->player;
    int mask = Ov020_GetFittingSlots(effect);
    Ov020Player *otherState;

    Ov020_BeginEventGroup();
    Ov020_RemoveSlotsFromPlay(effect, mask, 0);
    otherState = &gOv020_Duel.players[other & 1];
    for (i = 0; i < 2; i++) {
        player = data_ov020_0227f9cc.turnPlayer ^ i;
        for (slot = 0; slot <= 10; slot++) {
            if (mask & (1 << (player * 16 + slot))) {
                int id = Ov020_GetSlot(player, slot)->card.id;

                for (handIndex = otherState->handCount - 1; handIndex >= 0; handIndex--) {
                    if (Card_HasSameName(otherState->hand[handIndex].id, id)) {
                        Ov020CardWord *card = Ov020_GetCardWord(other, 0xb, handIndex);

                        Ov020_QueueRemoveFromPlayByHandCopy(other, card, other != effect->player ? 1 : 0);
                    }
                }
                func_ov020_021d98c4(other, (u16)id, 1, other != effect->player ? 1 : 0);
                if (Card_IsFusion(id) == 0) {
                    shuffle = 1;
                }
            }
        }
    }
    Ov020_EndEventGroup();
    if (shuffle) {
        Ov020_QueueWait(15);
        Ov020_QueueDeckShuffle(other);
    }
    return 0;
}
