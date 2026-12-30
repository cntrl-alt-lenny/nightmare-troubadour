#include "../game/ov020_slot_stats.h"
#include "../game/ov020_target_monster.h"

/* When targets[2] holds 2, control of the monster must also be able to change. */
int Ov020_FitsSlotEnemyController(Ov020Effect *effect, int player, int slot) {
    if (effect->targets[2] == 2) {
        if (Ov020_CanChangeControl(player, slot, effect->id) == 0) {
            return 0;
        }
        if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
            return 0;
        }
    }
    return Ov020_FitsSlotOpposingFaceUpMonsterTarget(effect, player, slot);
}
