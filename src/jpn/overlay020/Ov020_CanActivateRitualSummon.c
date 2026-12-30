#include "../game/ov020_shared.h"

extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountActiveCards(int id);
extern int func_ov020_0221f3bc(Ov020Effect *effect, int idx);

int Ov020_CanActivateRitualSummon(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int i;

    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (Ov020_CountActiveCards(0x13f2) != 0) {
        return 0;
    }
    for (i = 0; data_ov020_0227ba24[i].unk0_0 != 0; i++) {
        if (func_ov020_0221f3bc(effect, i) != 0) {
            return 1;
        }
    }
    return 0;
}
