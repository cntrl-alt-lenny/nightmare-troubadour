#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

extern int func_ov020_021c7c78(int player);

int Ov020_CanActivateFiendComedian(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (gOv020_Duel_GraveCount[(1 - effect->player) & 1].value == 0) {
        return 0;
    }
    return func_ov020_021c7c78(effect->player) != 0;
}
