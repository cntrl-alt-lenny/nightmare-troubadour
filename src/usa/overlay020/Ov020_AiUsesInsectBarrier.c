#include "../game/ov020_ai.h"
#include "../game/ov020_field_counts.h"

int Ov020_AiUsesInsectBarrier(Ov020Effect *effect, Ov020Effect *previous) {
    if (Ov020_AiAcceptsFieldDuplicate(effect, previous) != 0) {
        if (Ov020_CountFaceUpMonstersOfType(1 - effect->player, 0xa) > 0) {
            return 1;
        }
    }
    return 0;
}
