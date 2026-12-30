#include "game/ov020_areas.h"
#include "game/ov020_field.h"
#include "game/ov020_effects.h"
#include "game/card_ids.h"
#include "game/ov020_field_counts.h"
#include "game/ov020_leave_field.h"
#include "game/ov020_recheck.h"
#include "game/ov020_slot_stats.h"

s32 Ov020_RecheckMysticalBeastSerket(void) {
    s32 player;
    s32 slot;
    s32 pass;

    for (pass = 0; pass < 2; pass++) {
        player = DUEL.turnPlayer ^ pass;
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov020_IsCardActiveAt(player, slot, MYSTICAL_BEAST_SERKET) != 0 &&
                    Ov020_CountFaceUpCardsOf(player, CATHEDRAL_OF_NOBLES) == 0) {
                Ov020_DestroySlotBySourceId(player, slot, 0, 0);
                return 1;
            }
        }
    }
    return 0;
}
