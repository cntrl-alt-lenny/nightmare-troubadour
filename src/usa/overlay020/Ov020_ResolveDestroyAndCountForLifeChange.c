#include "../game/ov020_chain_state.h"

extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);
extern unsigned int Ov020_CountSetBits(unsigned int value);
extern void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);
extern void Ov020_QueueGainLifePoints(int player, int amount);

int Ov020_ResolveDestroyAndCountForLifeChange(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int mask;

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        mask = Ov020_GetFittingSlots(effect);
        gOv020_Chain.resolveValue = Ov020_CountSetBits(mask & Ov020_DestroySlots(effect, mask));
        return 0x7f;
    case 0x7f:
        switch (effect->id) {
        case 0x14aa:
            Ov020_DealEffectDamage(effect, 1 - effect->player, gOv020_Chain.resolveValue * 500);
            break;
        case 0x16d7:
            Ov020_DealEffectDamage(effect, 1 - effect->player, gOv020_Chain.resolveValue * 300);
            break;
        case 0x1665:
            Ov020_QueueGainLifePoints(effect->player, gOv020_Chain.resolveValue * 800);
            break;
        case 0x170f:
            Ov020_QueueGainLifePoints(effect->player, gOv020_Chain.resolveValue * 500);
            break;
        case 0x18dc:
            Ov020_DealEffectDamage(effect, 1 - effect->player, gOv020_Chain.resolveValue * 300);
            break;
        }
        return 0;
    }
    return 0;
}
