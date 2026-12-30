#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_resolve.h"

int Ov020_ResolveShift(Ov020Effect *a, Ov020Effect *b) {
    unsigned int v;
    if (a->effectNegated) {
        return 0;
    }
    switch (a->targets[1]) {
    case 1:
        return Ov020_ResolveRedirectEffectTarget(a, b);
    case 2:
        v = gOv020_Duel.flags;
        if (v & 1) {
            return 0;
        }
        if (((v >> 1) & 1) == 0) {
            return 0;
        }
        return Ov020_ResolveRedirectAttackToStoredTarget(a, b);
    default:
        return 0;
    }
}
