#include "../game/ov020_shared.h"

extern Ov020_02276474 *func_ov020_022740e4(int cardId);
extern int Card_IsMonster(int id);

Ov020_02276474 *func_ov020_022708c0(void *unused, int id, int allowFallback) {
    Ov020_02276474 *result = func_ov020_022740e4(id);

    if (allowFallback == 0) {
        return result;
    }
    if (result != 0) {
        return result;
    }
    return func_ov020_022740e4((Card_IsMonster(id) != 0) ? 0xfe0 : 0x1362);
}
