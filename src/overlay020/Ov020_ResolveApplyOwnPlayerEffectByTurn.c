#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020DuelView data_ov020_0228204c;
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov020_ResolveApplyOwnPlayerEffectByTurn(Ov020Effect *effect, Ov020Effect *unused1) {
    int turns;
    u8 parameter;

    if (effect->player == data_ov020_0228204c.turnPlayer) {
        turns = ((u32)data_ov020_0228204c.phase >= 1) << 1;
    } else {
        turns = 1;
    }
    parameter = turns & 0xf;
    Ov020_QueueAddPlayerEffect(effect->player, effect->id, (u16)((parameter << 4) | 1), 0);
    return 0;
}
