#include "../game/ov020_player_fields.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"
#include "game/ov020_areas.h"
#include "../game/ov020_slot_effects.h"

typedef unsigned short u16;
int Ov020_CanActivateGatherYourMind(Ov020Effect *self, Ov020Effect *unusedContext) {
    int v = (int)gOv020_Duel_DeckCount[self->player & 1].value;
    if (v != 0) {
        return Ov020_SlotHasEffect(self->player, PLAYER_EFFECTS, self->id) == 0;
    }
    return 0;
}
