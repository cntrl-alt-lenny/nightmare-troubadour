#include "../game/ov020_ai.h"
#include "../game/ov020_ai_targets.h"

int Ov020_AiUsesMassDriver(Ov020Effect *effect, Ov020Effect *previous) {
    if (effect->category == 0) {
        return Ov020_AiAcceptsFieldDuplicate(effect, previous);
    }
    return Ov020_AiFindPreferredTribute(effect->player, 0) >= 0;
}
