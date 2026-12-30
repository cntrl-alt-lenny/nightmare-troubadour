#include "../game/ov020_field.h"

int Ov020_AiUsesBurningLand(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    u32 side = effect->player;

    if (DUEL.players[(1 - side) & 1].lifePoints <= 500) {
        return 1;
    }
    return DUEL.players[side & 1].lifePoints > 1500;
}
