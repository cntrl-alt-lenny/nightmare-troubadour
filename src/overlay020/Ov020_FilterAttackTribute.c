#include "game/ov020_areas.h"
#include "game/ov020_battle.h"
#include "game/ov020_summon_materials.h"
#include "game/ov020_summon_rules.h"

/* A monster cannot tribute itself to pay for its own attack. */
int Ov020_FilterAttackTribute(int player, int area, int index) {
    int slot = area + index;

    if (slot <= LAST_MONSTER_SLOT &&
        Ov020_CanTribute(BATTLE.player, player, slot) != 0) {
        if (player != BATTLE.player || BATTLE.slot != slot) {
            return PICK_TARGET_MASK;
        }
    }
    return 0;
}
