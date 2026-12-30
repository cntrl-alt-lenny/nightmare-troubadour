#include "../game/ov020_effect.h"

extern int Ov020_CountRemovedMonstersExceptValue80(int player);

int Ov020_AiRepliesWithGraverobbersRetribution(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return Ov020_CountRemovedMonstersExceptValue80(1 - effect->player);
}
