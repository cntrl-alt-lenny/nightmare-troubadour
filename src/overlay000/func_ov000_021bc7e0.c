#include "game/ov000_shared.h"

extern Ov000_021bb7a0 *func_ov000_021bc80c(int id, int card);

int func_ov000_021bc7e0(int id, int card) {
    Ov000_021bb7a0 *entry = func_ov000_021bc80c(id, card);

    if (entry != 0) {
        return entry->unk0_19;
    }
    return 0;
}
