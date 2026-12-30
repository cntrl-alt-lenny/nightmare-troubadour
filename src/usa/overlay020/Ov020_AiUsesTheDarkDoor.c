#include "../game/ov020_ai.h"
#include "../game/ov020_field_counts.h"

int Ov020_AiUsesTheDarkDoor(Ov020Effect *effect, Ov020Effect *previous) {
    if (Ov020_AiAcceptsFieldDuplicate(effect, previous) != 0) {
        if (Ov020_CountMonstersWithFilters(1 - effect->player, 0, 1) > 0) {
            return 1;
        }
    }
    return 0;
}
