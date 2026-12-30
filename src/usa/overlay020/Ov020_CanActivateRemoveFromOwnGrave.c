#include "../game/ov020_effect.h"

extern int func_ov020_021c7c78(int player);
extern int func_ov020_021f15c4(Ov020Effect *effect, Ov020Effect *unusedContext);

int Ov020_CanActivateRemoveFromOwnGrave(Ov020Effect *effect, Ov020Effect *previous) {
    if (func_ov020_021c7c78(effect->player) == 0) {
        return 0;
    }
    return func_ov020_021f15c4(effect, previous);
}
