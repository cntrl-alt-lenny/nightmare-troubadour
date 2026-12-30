#include "../game/ov020_duel.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_activation_summon.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_events.h"
#include "../game/ov020_field_counts.h"
#include "../game/ov020_summon.h"
#include "../game/ov020_summon_rules.h"

int Ov020_ResolveRopeOfLife(Ov020Effect *self, Ov020Effect *previous) {
    int graveIndex;
    int result;
    switch (EFFECTS.resolveResult) {
    case 0x80:
        result = Ov020_CanActivateSpecialSummonWithFreeZone(self, previous);
        if (result == 0) {
            return 0;
        }
        Ov020_BeginEventGroup();
        EFFECTS.targetIndex = 0;
        return 0x7f;
    case 0x7f:
        if (EFFECTS.targetIndex < self->choiceCount && Ov020_CountFreeMonsterZones(self->player) !=
                0) {
            graveIndex = Ov020_FindInGrave(self->player, self->targets[EFFECTS.targetIndex]);
            if (graveIndex >= 0 && Ov020_CanSpecialSummonFromGrave(self->player, self->player,
                    graveIndex) != 0) {
                Ov020_StartSpecialSummonAskPosition(self->player,
                        &gOv020_Duel.players[self->player & 1].grave[graveIndex], 1,
                        self->id << 16);
            }
            EFFECTS.targetIndex++;
            return 0x7f;
        }
        return 0x7e;
    case 0x7e:
        Ov020_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}
