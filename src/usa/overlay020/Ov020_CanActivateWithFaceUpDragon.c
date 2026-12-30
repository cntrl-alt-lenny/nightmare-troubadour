#include "../game/ov020_effect.h"

extern int Ov020_CountFaceUpMonstersOfType(int player, int type);

int Ov020_CanActivateWithFaceUpDragon(Ov020Effect *effect, Ov020Effect *unusedContext) {
    return Ov020_CountFaceUpMonstersOfType(effect->player, 1) > 0;
}
