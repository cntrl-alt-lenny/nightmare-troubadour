#include "game/ov020_areas.h"
#include "../game/ov020_turn.h"
#include "game/card_ids.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_leave_field.h"
#include "../game/ov020_recheck.h"
#include "../game/ov020_slot_stats.h"

s32 Ov020_RecheckExodiaNecross(void) {
    s32 player, slot, pass;
    for (pass = 0; pass < 2; pass++) {
        player = TURN.turnPlayer ^ pass;
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov020_IsCardActiveAt(player, slot, EXODIA_NECROSS) != 0) {
                if (Ov020_CountInGraveByExactId(player, RIGHT_LEG_OF_THE_FORBIDDEN_ONE) == 0 ||
                        Ov020_CountInGraveByExactId(player, LEFT_LEG_OF_THE_FORBIDDEN_ONE) == 0 ||
                        Ov020_CountInGraveByExactId(player, RIGHT_ARM_OF_THE_FORBIDDEN_ONE) == 0 ||
                        Ov020_CountInGraveByExactId(player, LEFT_ARM_OF_THE_FORBIDDEN_ONE) == 0 ||
                        Ov020_CountInGraveByExactId(player, EXODIA_THE_FORBIDDEN_ONE) == 0) {
                    Ov020_DestroySlotBySourceId(player, slot, 0, 0);
                    return 1;
                }
            }
        }
    }
    return 0;
}
