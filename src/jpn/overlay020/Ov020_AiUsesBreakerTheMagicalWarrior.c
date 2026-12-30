#include "../game/ov020_ai.h"
#include "../game/ov020_ai_event.h"
#include "../game/ov020_field_counts.h"

int Ov020_AiUsesBreakerTheMagicalWarrior(Ov020Effect *effect, Ov020Effect *previous) {
    if (Ov020_AiHasFittingOpposingSlot(effect, previous) != 0) {
        return Ov020_CountSpellsAndTrapsWithFilters(1 - effect->player, 1, 0, 1) > 0;
    }
    return 0;
}
