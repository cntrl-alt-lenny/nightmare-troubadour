#include "../game/ov020_effect.h"

extern int Ov020_CountInGraveByExactId(int side, u32 id);
extern int Ov020_CountMonstersInHand(int player);

int Ov020_AiUsesMonsterReincarnation(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (Ov020_CountInGraveByExactId(effect->player, 0x1386) != 0) {
        return 1;
    }
    if (Ov020_CountInGraveByExactId(effect->player, 0x1387) != 0) {
        return 1;
    }
    return Ov020_CountMonstersInHand(effect->player) == 0;
}
