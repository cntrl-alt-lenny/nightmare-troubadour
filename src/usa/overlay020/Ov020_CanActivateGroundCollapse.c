#include "../game/ov020_effect.h"
#include "../game/ov020_slot_stats.h"

/* Ov020_CanActivateGroundCollapse: count mismatches of Ov020_IsZoneFreeIncludingBattle(i,j) over the
 * 2x5 grid i=0..1, j=0..4; return whether more than one mismatched. */

int Ov020_CanActivateGroundCollapse(Ov020Effect *unusedEffect, Ov020Effect *unusedContext) {
    int i, j, count = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j <= 4; j++) {
            if (Ov020_IsZoneFreeIncludingBattle(i, j)) count++;
        }
    }
    return count > 1;
}
