#include "game/ov020_shared.h"

extern int Ov020_CountActiveCards(int id);
extern int Ov020_CountListableCards(int player, int card, int filter);

int Ov020_CanActivateMiracleDig(Ov020_CanActivateMiracleDigRecord *effect, Ov020_CanActivateMiracleDigRecord *previous) {
    if (Ov020_CountActiveCards(0x1332) > 0) {
        return 0;
    }
    return Ov020_CountListableCards(effect->player, effect->id, 0) >= 5;
}
