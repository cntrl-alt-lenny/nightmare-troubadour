#include "../game/ov020_ai.h"

int Ov020_AiUsesCallOfTheMummy(Ov020Effect *effect, Ov020Effect *previous) {
    if (effect->category != 0) {
        return 1;
    }
    return Ov020_AiAcceptsFieldDuplicate(effect, previous);
}
