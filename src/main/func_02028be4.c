#include "game/card_text.h"

extern void func_02028898(int arg0);

void func_02028be4(void) {
    if (gCardText.visible != 0 && gCardText.icon != 0 && gCardText.phase != 0) {
        func_02028898(1);
        Sound_PlayEffect(0x35, -1, 0, 1);
    }
}
