#include "../game/ov020_chain.h"
#include "../game/ov020_field_counts.h"
#include "../game/ov020_request.h"

/* Has the opponent choose a Tribute, if they have one. */
int Ov020_ResolveShareThePain(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_CountTributableMonstersExcept(1 - effect->player, -1) == 0) {
        return 0;
    }
    Ov020_RequestTributeChoice(1 - effect->player, 0xffff, 1);
    return 0;
}
