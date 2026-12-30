#include "game/ov020_shared.h"

extern Ov020_02280274 data_ov020_02280274;
extern Ov020QueuedEffect data_ov020_02280574[];
extern Ov020EffectChain data_ov020_02280674;

int func_ov020_0222b4fc(u32 player, u32 slot, u32 copy) {
    int i = 0;
    Ov020QueuedEffect *link;
    int linkCount = data_ov020_02280674.count;
    Ov020QueuedEffect *pending;
    u32 pendingCount;
    u32 j;

    if (linkCount > 0) {
        link = data_ov020_02280574;
        do {
            if (link->player == player && link->slot == slot && link->copy == copy) {
                return 1;
            }
            i++;
            link++;
        } while (i < linkCount);
    }
    pending = data_ov020_02280274.pending;
    pendingCount = data_ov020_02280274.pendingCount;
    for (j = 0; j < pendingCount; j++, pending++) {
        if (pending->player == player && pending->slot == slot && pending->copy == copy) {
            return 1;
        }
    }
    return 0;
}
