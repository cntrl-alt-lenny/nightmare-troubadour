#include "../game/ov020_ai.h"
#include "../game/ov020_attack.h"
#include "../game/ov020_field_counts.h"

int Ov020_AiUsesValkyrionTheMagnaWarrior(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (Ov020_CanStillEnterBattlePhase(effect->player) != 0) {
        if (Ov020_CountMonsters(1 - effect->player) == 0) {
            return 1;
        }
    }
    return 0;
}
