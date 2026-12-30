#include "game/ov020_areas.h"
#include "game/ov020_duel.h"
#include "game/ov020_fusion_rules.h"

void *Ov020_FindHandOrFieldFusionMaterial(int a)
{
    u32 i;
    i = 0;
    if (i < gOv020_Duel.players[a & 1].handCount) {
        do {
            if (Ov020_GetHandOrFieldFusionAction(a, HAND, i))
                return &gOv020_Duel.players[a & 1].hand[i];
            i++;
        } while (i < gOv020_Duel.players[a & 1].handCount);
    }
    for (i = 0; (int)i <= 4; i++) {
        if (Ov020_GetHandOrFieldFusionAction(a, i, 0))
            return Ov020_GetSlot(a, i);
    }
    return 0;
}
