#include "game/ov020_chain_state.h"

typedef struct {
    u8 pad0[0x6c];
    u16 unk6C;
} Unk_02282a4c;

extern void Ov020_RequestDiscard(s32 player, s32 count, s32 monstersOnly, s32 opposingEffect);
extern void Ov020_RequestChooseOtherHandCard(int player, int effectId, int value);
extern void Ov020_DiscardHandCard(int player, int handIndex, int opposing);
extern Unk_02282a4c data_ov020_02282a4c;

int Ov020_ResolveDiscardFromChosenHand(Ov020Effect *effect) {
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
        Ov020_DiscardHandCard(1 - effect->player, data_ov020_02282a4c.unk6C, 1);
        return 0;
    }
    return 0;
}
