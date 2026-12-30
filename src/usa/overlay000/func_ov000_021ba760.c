#include "../game/ov000_shared.h"

extern Ov000_021bb7a0 *func_ov000_021ba888(int id);
extern int func_ov000_021ba8e8(int id);

Ov000_021bb7a0 *func_ov000_021ba760(int id, int card) {
    Ov000_021bb7a0 *entries = func_ov000_021ba888(id);
    int count = func_ov000_021ba8e8(id);
    int i;

    for (i = 0; i < count; i++) {
        if (card == entries[i].unk0) {
            return &entries[i];
        }
    }
    return 0;
}
