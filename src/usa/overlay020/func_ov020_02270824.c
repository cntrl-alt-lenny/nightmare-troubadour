#include "../game/ov020_shared.h"

extern Ov020_02276504 *func_ov020_02274174(int cardId);

Ov020_02276504 *func_ov020_02270824(void *unused, int cardId, int allowFallback) {
    Ov020_02276504 *view = func_ov020_02274174(cardId);

    if (allowFallback == 0) {
        return view;
    }
    if (view != 0) {
        return view;
    }
    return func_ov020_02274174(0xfa7);
}
