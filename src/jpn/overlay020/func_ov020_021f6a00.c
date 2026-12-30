#include "../game/ov020_list_actions.h"

int func_ov020_021f6a00(Ov020Effect *effect, Ov020Effect *unusedContext) {
    return Ov020_CountHandExceptSource(effect, effect->player) == 0 ? 1 : 0;
}
