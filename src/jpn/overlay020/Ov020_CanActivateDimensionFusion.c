#include "../game/ov020_field_counts.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_summon_rules.h"

struct Ov020Effect;
int Ov020_CanActivateDimensionFusion(Ov020Effect *a, Ov020Effect *unusedContext) {
    int i;
    for (i = 0; i < 2; i++) {
        if (Ov020_CountFreeMonsterZonesFor(a, i) == 0) {
            continue;
        }
        if (Ov020_CanSpecialSummon(i) == 0) {
            continue;
        }
        if (Ov020_CountListableCards(i, *(unsigned short *)a, 0) != 0) {
            return 1;
        }
    }
    return 0;
}
