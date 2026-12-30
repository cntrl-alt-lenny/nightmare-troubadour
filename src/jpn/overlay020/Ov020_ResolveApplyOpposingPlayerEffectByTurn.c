#include "../game/ov020_slot_effects.h"
#include "../game/ov020_turn.h"
#include "../game/ov020_resolve.h"

int Ov020_ResolveApplyOpposingPlayerEffectByTurn(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player = effect->player;
    int flag = (TURN.turnPlayer == 1 - player) ? 1 : 0;
    unsigned short packed = (unsigned short)(((unsigned char)(flag + 1) << 4) | 1);

    Ov020_QueueAddPlayerEffect(1 - player, effect->id, packed, 0);
    return 0;
}
