#include "../game/ov020_shared.h"

extern int func_02027048(int cardId);

Ov020_02276474 *func_ov020_02273e50(int cardId) {
    Ov020_02276474 *entry = data_0206a330;
    int id = func_02027048(cardId);

    for (; entry->id >= 0; entry++) {
        if (entry->id == id) {
            return entry;
        }
    }
    return 0;
}
