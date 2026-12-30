#include "../game/ov020_effect.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CountMonstersWithFilters(int player, int faceUpOnly, int attackOnly);

int Ov020_CanActivateMakiu(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (data_ov020_0227fc6c.phase != 2) {
        return 0;
    }
    return Ov020_CountMonstersWithFilters(1 - effect->player, 1, 0) > 0;
}
