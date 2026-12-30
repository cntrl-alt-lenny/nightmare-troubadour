#include "game/ov020_shared.h"

extern Ov020_02276504 data_0206bd90[];
extern int func_02027238(int cardId);

Ov020_02276504 *func_ov020_02276504(int cardId) {
    Ov020_02276504 *entry = data_0206bd90;
    int id = func_02027238(cardId);

    for (; entry->id >= 0; entry++) {
        if (entry->id == id) {
            return entry;
        }
    }
    return 0;
}
