#include "game/main_shared.h"
#include "game/ov010_shared.h"

extern int func_02027238(int cardId);

Main_0206c0e0 *func_ov010_021be8b8(void *unused, int cardId) {
    Main_0206c0e0 *entry = data_0206c0e0;

    cardId = func_02027238(cardId);
    for (; entry->id >= 0; entry++) {
        if (entry->id == cardId) {
            return entry;
        }
    }
    return 0;
}
