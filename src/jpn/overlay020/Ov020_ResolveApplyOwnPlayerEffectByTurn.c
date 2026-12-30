#include "../game/ov020_slot_effects.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_turn_view.h"

int Ov020_ResolveApplyOwnPlayerEffectByTurn(Ov020Effect *effect, Ov020Effect *unused1) {
    int turns;
    u8 parameter;

    if (effect->player == data_ov020_0227f9cc.turnPlayer) {
        turns = (data_ov020_0227f9cc.phase >= 1) << 1;
    } else {
        turns = 1;
    }
    parameter = turns & 0xf;
    Ov020_QueueAddPlayerEffect(effect->player, effect->id, (u16)((parameter << 4) | 1), 0);
    return 0;
}
