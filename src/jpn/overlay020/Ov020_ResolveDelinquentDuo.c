#include "../game/ov020_chain_state.h"

extern void Ov020_RequestRandomDiscard(int player, int opposingEffect, int count);
extern void Ov020_RequestDiscard(int player, int count, int monstersOnly, int opposingEffect);

int Ov020_ResolveDelinquentDuo(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player = effect->targets[0] & 1;

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        Ov020_RequestRandomDiscard(player, 1, 1);
        return 0x7f;
    case 0x7f:
        Ov020_RequestDiscard(player, 1, 0, 1);
        return 0x7e;
    }
    return 0;
}
