#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_list_actions.h"

void Ov020_ListCardsForPrimalSeed(int aArg, int unused1, int unused2)
{
    u32 a = aArg;
    u32 i = 0;
    u32 idx = a & 1;
    u32 n = gOv020_RemovedCounts[idx].value;

    if (i < n) {
        do {
            Ov020_AddToCardList(a, REMOVED, i);
            i++;
        } while (i < gOv020_Duel.players[idx].removedCount);
    }
}
