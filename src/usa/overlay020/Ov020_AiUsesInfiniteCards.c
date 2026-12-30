#include "../game/ov020_player_fields.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_ai.h"

int Ov020_AiUsesInfiniteCards(Ov020Effect *effect, Ov020Effect *previous) {
    if (Ov020_AiAcceptsFieldDuplicate(effect, previous) != 0) {
        if (gOv020_HandCounts[effect->player & 1].value > 5) {
            return 1;
        }
    }
    return 0;
}
