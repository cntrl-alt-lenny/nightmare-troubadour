#include "game/ov020_effect.h"

extern int Ov020_CountActiveCards(int id);

int Ov020_CanActivateTurnMonsterFaceDown(Ov020Effect *effect, Ov020Effect *previous) {
    return Ov020_CountActiveCards(0x135d) == 0;
}
