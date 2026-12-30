#include "../game/ov020_list.h"
#include "../game/ov020_list_entries.h"

/* A miss returns the entry at count, just beyond the populated part. */
Ov020CardWord *Ov020_GetListCardByOrder(int order) {
    u32 i;

    for (i = 0; i < gOv020_CardList.count; i++) {
        if (order == (gOv020_CardList.areaAndOrder[i] >> 8)) {
            return &gOv020_CardListCards[i];
        }
    }
    return &gOv020_CardListCards[i];
}
