#include "../game/ov020_chain_state.h"
#include "../game/ov020_request_values.h"

extern int Ov020_HasDiscardCostCards(int player, int count, int excludedCopy, int monstersOnly, int spellsOnly);
extern void Ov020_RequestCardPrompt(int player, int effectId);
extern void Ov020_RequestDiscardAsCost(int player, int count, int monstersOnly, int spellsOnly);
extern u32 Card_GetType(int id);
extern void Ov020_DisableSlotCopyAndShowNegation(int player, int area, int copy);
extern int func_ov020_021d5910(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveMagicDrain(Ov020Effect *effect, Ov020Effect *previous) {
    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_HasDiscardCostCards(1 - effect->player, 1, 0, 0, 1) == 0) {
            return 0x7e;
        }
        Ov020_RequestCardPrompt(1 - effect->player, effect->id);
        return 0x7f;
    case 0x7f:
        if (data_ov020_0228066c.replyValues[0] == 0) {
            return 0x7e;
        }
        Ov020_RequestDiscardAsCost(1 - effect->player, 1, 0, 1);
        return 0;
    case 0x7e:
        if (previous != 0 && Card_GetType(previous->id) == 0x16) {
            previous->activationNegated = 1;
            previous->effectNegated = previous->activationNegated;
            previous->sendToGrave = previous->effectNegated;
            Ov020_DisableSlotCopyAndShowNegation(previous->player, previous->slot, previous->copy);
            func_ov020_021d5910(effect, previous->player, previous->slot);
        }
        return 0;
    }
    return 0;
}
