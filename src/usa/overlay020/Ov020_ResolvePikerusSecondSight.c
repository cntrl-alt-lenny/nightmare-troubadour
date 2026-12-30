#include "../game/ov020_slot_effects.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_turn_view.h"

int Ov020_ResolvePikerusSecondSight(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    u8 countdown = (effect->player == data_ov020_0227fc6c.turnPlayer) + 2;

    Ov020_QueueAddPlayerEffect(1 - effect->player, effect->id, (u16)((countdown << 4) | 1), 0);
    return 0;
}
