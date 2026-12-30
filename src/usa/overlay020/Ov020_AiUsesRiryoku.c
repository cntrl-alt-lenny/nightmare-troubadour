#include "../game/ov020_ai.h"
#include "../game/ov020_attack.h"
#include "../game/ov020_field_counts.h"

int Ov020_AiUsesRiryoku(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (Ov020_CanStillEnterBattlePhase(effect->player)) {
        return Ov020_CountMonstersWithFilters(effect->player, 1, 1) > 0;
    }
    return 0;
}
