#include "../game/ov020_turn_view.h"
#include "../game/ov020_effect.h"
#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_activation_summon.h"
#include "../game/ov020_slot_effects.h"

struct Ov020Effect;

int Ov020_CanActivateLastWill(Ov020Effect *self, Ov020Effect *arg) {
    if (arg != 0)
        return 0;
    if (data_ov020_0227fc6c.turnPlayer != self->player)
        return 0;
    if (gOv020_Duel.flags & 1)
        return 0;
    if (Ov020_CanActivateSpecialSummonWithFreeZone((struct Ov020Effect *)self, arg) == 0)
        return 0;
    if (!(((Ov020_GetSlot(self->player, PLAYER_EFFECTS)->flags >> 24) & 0xff) &
            1))
        return 0;
    if (Ov020_SlotHasEffect(self->player, PLAYER_EFFECTS, self->id) != 0)
        return 1;
    return 0;
}
