#include "../game/ov020_effect.h"

extern int func_ov020_021c250c(int player, int cardId);

int Ov020_CanActivateWithDarkMagician(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (func_ov020_021c250c(effect->player, 0xfc9) > 0) {
        return 1;
    }
    return func_ov020_021c250c(effect->player, 0x142d) > 0;
}
