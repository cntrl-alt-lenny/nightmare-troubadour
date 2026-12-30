#include "../game/ov000_shared.h"

extern Ov000_021bb7a0 *func_ov000_021ba660(int id, int card);

int func_ov000_021ba634(int id, int card) {
    Ov000_021bb7a0 *entry = func_ov000_021ba660(id, card);

    if (entry != 0) {
        return entry->unk0_19;
    }
    return 0;
}
