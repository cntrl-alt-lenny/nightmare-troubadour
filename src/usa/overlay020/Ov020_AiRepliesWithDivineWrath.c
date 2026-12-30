#include "../game/ov020_duel.h"
#include "../game/ov020_ai.h"

int Ov020_AiRepliesWithDivineWrath(Ov020Effect *effect, Ov020Effect *previous) {
    unsigned int slot;

    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    slot = previous->slot;
    if (slot > 4) {
        return 0;
    }
    return gOv020_Duel.flags & 1;
}
