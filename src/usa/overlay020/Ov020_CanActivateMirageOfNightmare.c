#include "../game/ov020_player_fields.h"
#include "../game/ov020_turn_view.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_slot_effects.h"

int Ov020_CanActivateMirageOfNightmare(Ov020Effect *p, Ov020Effect *unusedContext) {
    if (data_ov020_0227fc6c.turnPlayer != p->player) {
        return gOv020_HandCounts[p->player & 1].value < 4;
    }
    return Ov020_SlotHasEffect(p->player, p->slot, p->id);
}
