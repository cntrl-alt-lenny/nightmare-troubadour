#include "../game/ov020_effect.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_list_actions.h"

int Ov020_CanActivateBeckoningLight(Ov020Effect *self, Ov020Effect *unusedContext) {
    int result1 = Ov020_CountHandExceptSource(self, self->player);
    int result2 = Ov020_CountInGraveByAttribute(self->player, 1);
    if (result2 == 0) return 0;
    if (result1 != 0) {
        return result1 <= result2;
    }
    return 0;
}
