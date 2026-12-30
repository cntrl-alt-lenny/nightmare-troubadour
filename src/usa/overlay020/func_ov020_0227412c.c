#include "../game/main_shared.h"

extern int func_02027090(int cardId);

Main_0206c0e0 *func_ov020_0227412c(int cardId) {
    Main_0206c0e0 *entry = data_0206b4a0;
    int id = func_02027090(cardId);

    for (; entry->id >= 0; entry++) {
        if (entry->id == id) {
            return entry;
        }
    }
    return 0;
}
