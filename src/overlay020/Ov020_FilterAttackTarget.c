#include "game/ov020_areas.h"
#include "game/ov020_battle.h"
#include "game/ov020_attack.h"

/* The selection handler expects a mask of actions allowed at this location. */
int Ov020_FilterAttackTarget(int player, int area, int index) {
    int attacker = BATTLE.player;
    int slot;

    if (player != attacker) {
        slot = area + index;
        if (slot <= LAST_MONSTER_SLOT &&
                Ov020_CanAttackMonster(attacker, BATTLE.slot, player, slot, 1) != 0) {
            return PICK_TARGET_MASK;
        }
    }
    return 0;
}
