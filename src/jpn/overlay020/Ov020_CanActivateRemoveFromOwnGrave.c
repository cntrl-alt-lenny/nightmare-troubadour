#include "../game/ov020_effect.h"

extern int func_ov020_021c7b34(int player);
extern int func_ov020_021f13cc(Ov020Effect *effect, Ov020Effect *unusedContext);

int Ov020_CanActivateRemoveFromOwnGrave(Ov020Effect *effect, Ov020Effect *previous) {
    if (func_ov020_021c7b34(effect->player) == 0) {
        return 0;
    }
    return func_ov020_021f13cc(effect, previous);
}
