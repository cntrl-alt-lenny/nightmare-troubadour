#include "../game/ov020_ai.h"
#include "../game/ov020_field_counts.h"

int Ov020_AiUsesCathedralOfNobles(Ov020Effect *effect, Ov020Effect *previous) {
    if (effect->category != 0) {
        if (Ov020_CountSpellsAndTrapsWithFilters(1 - effect->player, 1, 0, 0) != 0) {
            return 0;
        }
        return Ov020_CountMonsters(1 - effect->player) == 0;
    }
    return Ov020_AiAcceptsFieldDuplicate(effect, previous);
}
