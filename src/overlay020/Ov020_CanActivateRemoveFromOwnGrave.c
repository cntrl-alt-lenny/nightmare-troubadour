#include "game/ov020_effect.h"

extern int func_ov020_021c9d34(int player);
/* Empty list: the definition names only the effect, but this caller also passes the previous one. */
extern int func_ov020_021f36cc();

int Ov020_CanActivateRemoveFromOwnGrave(Ov020Effect *effect, Ov020Effect *previous) {
    if (func_ov020_021c9d34(effect->player) == 0) {
        return 0;
    }
    return func_ov020_021f36cc(effect, previous);
}
