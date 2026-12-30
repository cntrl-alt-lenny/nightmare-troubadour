#include "../game/card_text.h"

extern struct SoundEntry *func_0202d528(int sound, int slot, int value, int flags);

extern void func_020286b0(int arg0);

void func_020289fc(void) {
    if (gCardText.visible != 0 && gCardText.icon != 0 && gCardText.phase != 0) {
        func_020286b0(1);
        func_0202d528(0x35, -1, 0, 1);
    }
}
