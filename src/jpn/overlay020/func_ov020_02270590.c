#include "../game/ov020_shared.h"

extern Ov020_02276504 *func_ov020_02273ee0(int cardId);

Ov020_02276504 *func_ov020_02270590(void *unused, int cardId, int allowFallback) {
    Ov020_02276504 *view = func_ov020_02273ee0(cardId);

    if (allowFallback == 0) {
        return view;
    }
    if (view != 0) {
        return view;
    }
    return func_ov020_02273ee0(0xfa7);
}
