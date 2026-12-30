#include "game/ov020_effect.h"
#include "game/ov020_turn_view.h"

extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov020_ResolvePikerusSecondSight(Ov020Effect *effect) {
    u8 countdown = (effect->player == data_ov020_0228204c.turnPlayer) + 2;

    Ov020_QueueAddPlayerEffect(1 - effect->player, effect->id, (u16)((countdown << 4) | 1), 0);
    return 0;
}
