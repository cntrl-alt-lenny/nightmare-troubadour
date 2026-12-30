#include "../game/main_shared.h"

extern int func_02027048(int cardId);

Main_0206c0e0 *func_ov020_02273e98(int cardId) {
    Main_0206c0e0 *entry = data_0206b440;
    int id = func_02027048(cardId);

    for (; entry->id >= 0; entry++) {
        if (entry->id == id) {
            return entry;
        }
    }
    return 0;
}
