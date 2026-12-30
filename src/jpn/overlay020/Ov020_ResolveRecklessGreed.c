#include "../game/ov020_turn_view.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_piles.h"
#include "../game/ov020_slot_effects.h"

int Ov020_ResolveRecklessGreed(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    if (self->effectNegated != 0) return 0;
    if (Ov020_QueueEffectDraw(self->player, 2) != 0) {
        int match = (data_ov020_0227f9cc.turnPlayer == self->player) ? 1 : 0;
        unsigned char tmp = (unsigned char)(match + 3);
        u16 packed = (tmp << 4) | 1;
        Ov020_QueueAddPlayerEffect(self->player, self->id, packed, 0);
    }
    return 0;
}
