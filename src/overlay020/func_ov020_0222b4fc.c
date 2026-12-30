#include "game/ov020_chain_state.h"

typedef struct {
    u8 pad0[0x80];
    u16 unk80;
} Unk_02280674;

extern Ov020Effect data_ov020_02280574[];
extern Unk_02280674 data_ov020_02280674;

int func_ov020_0222b4fc(u32 player, u32 slot, u32 copy) {
    int i = 0;
    Ov020Effect *link;
    int linkCount = data_ov020_02280674.unk80;
    Ov020Effect *pending;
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
    pending = gOv020_Chain.pending;
    pendingCount = gOv020_Chain.pendingCount;
    for (j = 0; j < pendingCount; j++, pending++) {
        if (pending->player == player && pending->slot == slot && pending->copy == copy) {
            return 1;
        }
    }
    return 0;
}
