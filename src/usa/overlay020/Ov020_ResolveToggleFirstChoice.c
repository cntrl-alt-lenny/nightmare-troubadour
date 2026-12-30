#include "../game/ov020_chain.h"

/* Unless this effect is negated, turns the first choice of the previous effect from 0 to 1, and any
 * other value to 0. */
int Ov020_ResolveToggleFirstChoice(Ov020Effect *effect, Ov020Effect *previous) {
    if (effect->effectNegated) {
        return 0;
    }
    previous->targets[0] = previous->targets[0] == 0;
    return 0;
}
