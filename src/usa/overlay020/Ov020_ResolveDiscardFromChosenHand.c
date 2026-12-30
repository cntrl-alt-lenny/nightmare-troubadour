#include "../game/ov020_chain_state.h"
#include "../game/ov020_request_values.h"

extern void Ov020_RequestDiscard(s32 player, s32 count, s32 monstersOnly, s32 opposingEffect);
extern void Ov020_RequestChooseOtherHandCard(int player, int effectId, int value);
extern void Ov020_DiscardHandCard(int player, int handIndex, int opposing);

int Ov020_ResolveDiscardFromChosenHand(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int target = effect->targets[0] & 1;

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (target == effect->player) {
            Ov020_RequestDiscard(target, 1, 0, 0);
            return 0;
        }
        Ov020_RequestChooseOtherHandCard(effect->player, effect->id, 1);
        return 0x7f;
    case 0x7f:
        Ov020_DiscardHandCard(1 - effect->player, data_ov020_0228066c.replyValues[0], 1);
        return 0;
    }
    return 0;
}
