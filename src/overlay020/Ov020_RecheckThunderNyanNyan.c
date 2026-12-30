#include "game/ov020_areas.h"
#include "game/ov020_field.h"
#include "game/ov020_effects.h"
#include "game/card_ids.h"
#include "game/ov020_field_counts.h"
#include "game/ov020_leave_field.h"
#include "game/ov020_recheck.h"
#include "game/ov020_slot_stats.h"

int Ov020_RecheckThunderNyanNyan(void) {
    int player;
    int slot;
    int pass;

    for (pass = 0; pass < 2; pass++) {
        player = DUEL.turnPlayer ^ pass;
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov020_IsCardActiveAt(player, slot, THUNDER_NYAN_NYAN) &&
                    func_ov020_02229f60(player)) {
                Ov020_DestroySlotBySourceId(player, slot, 0, 0);
                return 1;
            }
        }
    }
    return 0;
}
