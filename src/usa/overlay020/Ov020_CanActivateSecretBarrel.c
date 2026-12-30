#include "../game/ov020_player_fields.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_field_counts.h"
#include "../game/ov020_duel.h"
typedef unsigned short u16;

int Ov020_CanActivateSecretBarrel(Ov020Effect *self, Ov020Effect *unusedContext) {
    int r = Ov020_CountFieldCardsIncludingBattle(1 - self->player);
    int t = (int)gOv020_HandCounts[(1 - self->player) & 1].value;
    return (t + r) > 0;
}
