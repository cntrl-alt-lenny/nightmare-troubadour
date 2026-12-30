#include "../game/ov020_shared.h"
#include "../game/ov020_chain_state.h"

extern Ov020Effect data_ov020_0227e194[];

int func_ov020_0222939c(u32 player, u32 slot, u32 copy) {
    int i = 0;
    Ov020Effect *link;
    int linkCount = data_ov020_0227e294.count;
    Ov020Effect *pending;
    u32 pendingCount;
    u32 j;

    if (linkCount > 0) {
        link = data_ov020_0227e194;
        do {
            if (link->player == player && link->slot == slot && link->copy == copy) {
                return 1;
            }
            i++;
            link++;
        } while (i < linkCount);
    }
    pending = gOv020_Chain.pending;
    pendingCount = gOv020_Chain.pendingCount;
    for (j = 0; j < pendingCount; j++, pending++) {
        if (pending->player == player && pending->slot == slot && pending->copy == copy) {
            return 1;
        }
    }
    return 0;
}
