/* Only result 1 proceeds to the tribute. Pass other results back unchanged. */

#include "../game/ov020_effect.h"
#include "../game/ov020_start_effect.h"

int Ov020_StartOptionalSelfTribute(Ov020Effect *effect, Ov020Effect *previous) {
    int n = Ov020_StartOptionalActivation(effect, previous);
    if (n != 1) return n;
    return Ov020_StartTributeSelf(effect, previous);
}
