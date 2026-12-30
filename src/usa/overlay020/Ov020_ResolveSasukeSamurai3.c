#include "../game/ov020_effect.h"
#include "../game/ov020_piles.h"
#include "../game/ov020_player_fields.h"

int Ov020_ResolveSasukeSamurai3(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    int player = 1 - self->player;

    Ov020_QueueEffectDraw(player, 7 - gOv020_HandCounts[player & 1].value);
    return 0;
}
