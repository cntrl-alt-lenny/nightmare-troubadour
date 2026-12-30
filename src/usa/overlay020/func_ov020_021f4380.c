#include "../game/ov020_effect.h"

extern int Ov020_FindFreeMonsterZoneUncapped(int player);
extern int Ov020_CanSpecialSummon(int player);

int func_ov020_021f4380(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (Ov020_FindFreeMonsterZoneUncapped(effect->player) < 0) {
        return 0;
    }
    return Ov020_CanSpecialSummon(effect->player) != 0;
}
