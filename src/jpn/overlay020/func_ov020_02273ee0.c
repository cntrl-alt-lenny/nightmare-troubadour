#include "../game/ov020_shared.h"

extern int func_02027048(int cardId);

Ov020_02276504 *func_ov020_02273ee0(int cardId) {
    Ov020_02276504 *entry = data_0206b0f0;
    int id = func_02027048(cardId);

    for (; entry->id >= 0; entry++) {
        if (entry->id == id) {
            return entry;
        }
    }
    return 0;
}
