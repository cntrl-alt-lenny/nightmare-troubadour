#include "../game/ov020_effect.h"

extern int Ov020_CountSpellsAndTraps(int a);

int func_ov020_02252e94(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int opposingCount = Ov020_CountSpellsAndTraps(1 - effect->player);

    return opposingCount > Ov020_CountSpellsAndTraps(effect->player);
}
