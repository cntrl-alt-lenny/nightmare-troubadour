#include "../game/ov020_shared.h"

extern int func_02027090(int cardId);

Ov020_02276504 *func_ov020_02274174(int cardId) {
    Ov020_02276504 *entry = data_0206b150;
    int id = func_02027090(cardId);

    for (; entry->id >= 0; entry++) {
        if (entry->id == id) {
            return entry;
        }
    }
    return 0;
}
