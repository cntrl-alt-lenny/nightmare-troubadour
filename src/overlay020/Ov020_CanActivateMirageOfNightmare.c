#include "game/ov020_effect.h"
#include "game/ov020_duel.h"
#include "game/ov020_slot_effects.h"

int Ov020_CanActivateMirageOfNightmare(Ov020Effect *p)
{
    if (gOv020_Duel.turnPlayer != p->player) {
        return gOv020_Duel.players[p->player & 1].handCount < 4;
    }
    return Ov020_SlotHasEffect(p->player, p->slot, p->id);
}
