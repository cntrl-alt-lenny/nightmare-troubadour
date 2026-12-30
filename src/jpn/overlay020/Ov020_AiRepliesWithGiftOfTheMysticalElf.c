#include "../game/ov020_effect.h"

extern int Ov020_CountMonstersWithFilters(int player, int faceUpOnly, int attackOnly);
extern int Ov020_AiRateLifeGain(int player);

int Ov020_AiRepliesWithGiftOfTheMysticalElf(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int n = Ov020_CountMonstersWithFilters(1 - effect->player, 0, 0);

    n = n + Ov020_CountMonstersWithFilters(effect->player, 0, 0);
    if (n <= 2) {
        return 0;
    }
    return Ov020_AiRateLifeGain(effect->player);
}
