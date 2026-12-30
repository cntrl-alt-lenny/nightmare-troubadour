#include "game/ov020_duel.h"
#include "game/ov020_effect.h"
#include "game/ov020_list_actions.h"
#include "game/ov020_summon_rules.h"

int Ov020_CanActivateNinjitsuArtOfTransformation(Ov020Effect *self) {
    if (Ov020_CanSpecialSummon(self->player) != 0) {
        return ((int)gOv020_Duel.players[self->player & 1].deckCount
                + Ov020_CountHandExceptSource(self, self->player)) != 0;
    }
    return 0;
}
