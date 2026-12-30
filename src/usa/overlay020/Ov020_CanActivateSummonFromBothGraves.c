#include "../game/ov020_effect.h"
#include "../game/ov020_activation_summon.h"
#include "../game/ov020_field_counts.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_summon_rules.h"

int Ov020_CanActivateSummonFromBothGraves(Ov020Effect *self, Ov020Effect *unused1) {
    int i;
    if (Ov020_CanSpecialSummon(self->player) == 0) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (Ov020_CountFreeMonsterZonesFor(self, i) == 0) {
            return 0;
        }
        if (Ov020_CountListableCards(i, self->id, 0) == 0) {
            return 0;
        }
    }
    return 1;
}
