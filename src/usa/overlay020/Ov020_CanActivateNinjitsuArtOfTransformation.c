#include "../game/ov020_player_fields.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_summon_rules.h"

int Ov020_CanActivateNinjitsuArtOfTransformation(Ov020Effect *self, Ov020Effect *unusedContext) {
    if (Ov020_CanSpecialSummon(self->player) != 0) {
        return ((int)gOv020_Duel_DeckCount[self->player & 1].value
                + Ov020_CountHandExceptSource(self, self->player)) != 0;
    }
    return 0;
}
