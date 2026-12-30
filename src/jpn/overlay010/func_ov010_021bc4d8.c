#include "../game/main_shared.h"
#include "../game/ov010_shared.h"

extern int func_02027048(int cardId);

Main_0206c0e0 *func_ov010_021bc4d8(void *unused, int cardId) {
    Main_0206c0e0 *entry = data_0206b440;

    cardId = func_02027048(cardId);
    for (; entry->id >= 0; entry++) {
        if (entry->id == cardId) {
            return entry;
        }
    }
    return 0;
}
