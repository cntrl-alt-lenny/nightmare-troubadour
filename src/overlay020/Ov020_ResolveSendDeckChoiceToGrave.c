#include "game/ov020_chain_state.h"
#include "game/ov020_request_values.h"

extern void Ov020_RequestCardListChoice(int player, int effectId, int value);
extern void func_ov020_021dbd6c(int player, u16 card, int arg2, int arg3);
extern void Ov020_RequestShowOtherDeck(int player);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveSendDeckChoiceToGrave(Ov020Effect *effect) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        Ov020_RequestCardListChoice(1 - effect->player, effect->id, 0);
        return 0x7f;
    case 0x7f:
        if (data_ov020_02282a4c.replyValues[0] == 0) {
            return 0x7e;
        }
        func_ov020_021dbd6c(1 - effect->player, data_ov020_02282a4c.replyValues[0], 0, 1);
        return 0x7d;
    case 0x7e:
        Ov020_RequestShowOtherDeck(effect->player);
        return 0x7d;
    case 0x7d:
        Ov020_QueueDeckShuffle(1 - effect->player);
        return 0;
    }
    return 0;
}
