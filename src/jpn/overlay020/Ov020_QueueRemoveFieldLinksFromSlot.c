#include "../game/ov020_effects.h"
#include "../game/ov020_queue.h"

/* Pass the packed slot to Ov020_QueueRemoveSlotLinkBySource for both players and all 11 slots. */

void Ov020_QueueRemoveFieldLinksFromSlot(int lo, int hi)
{
    int i, j;
    unsigned short packed = (unsigned short)(((unsigned char)lo) |
                                              (((unsigned char)hi) << 8));
    for (i = 0; i < 2; i++)
        for (j = 0; j <= 10; j++)
            Ov020_QueueRemoveSlotLinkBySource(i, j, packed, 1);
}
