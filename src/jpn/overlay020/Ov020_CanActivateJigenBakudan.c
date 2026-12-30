#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_CanTribute(int player, int a, int b);

int Ov020_CanActivateJigenBakudan(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (effect->event == 2) {
        if (((Ov020_GetSlot(effect->player, effect->slot)->flags >> 4) & 1) == 0) {
            return 0;
        }
        if (Ov020_CanTribute(effect->player, effect->player, effect->slot) == 0) {
            return 0;
        }
    }
    return 1;
}
