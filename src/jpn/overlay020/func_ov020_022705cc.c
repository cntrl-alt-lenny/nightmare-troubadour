#include "../game/main_shared.h"

extern Main_0206c0e0 *func_ov020_02273e98(int cardId);
extern int Card_IsMonster(int id);

Main_0206c0e0 *func_ov020_022705cc(void *unused, int id, int allowFallback) {
    Main_0206c0e0 *result = func_ov020_02273e98(id);

    if (allowFallback == 0) {
        return result;
    }
    if (result != 0) {
        return result;
    }
    return func_ov020_02273e98((Card_IsMonster(id) != 0) ? 0xfe0 : 0x1362);
}
