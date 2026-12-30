#include "../game/ov020_effect.h"

extern int Ov020_CountSpellsAndTraps(int a);

int Ov020_AiUsesInfernoFireBlast(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return Ov020_CountSpellsAndTraps(1 - effect->player) > 0;
}
