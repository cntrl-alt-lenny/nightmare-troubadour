#include "game/ov020_shared.h"

extern Ov020_02276474 data_0206afd0[];
extern int func_02027238(int cardId);

Ov020_02276474 *func_ov020_02276474(int cardId) {
    Ov020_02276474 *entry = data_0206afd0;
    int id = func_02027238(cardId);

    for (; entry->id >= 0; entry++) {
        if (entry->id == id) {
            return entry;
        }
    }
    return 0;
}
