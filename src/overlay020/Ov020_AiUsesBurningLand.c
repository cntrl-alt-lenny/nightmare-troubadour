#include "game/ov020_field.h"
#include "game/ov020_ai.h"

s32 Ov020_AiUsesBurningLand(Ov020Effect *effect) {
    u32 side = effect->player;

    if (DUEL.players[(1 - side) & 1].lifePoints <= 500) {
        return 1;
    }
    return DUEL.players[side & 1].lifePoints > 1500;
}
