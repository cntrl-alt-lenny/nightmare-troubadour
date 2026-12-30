#include "../game/card_text.h"

extern struct SoundEntry *func_0202d568(int sound, int slot, int value, int flags);

extern void func_020286f0(int arg0);

void func_02028a3c(void) {
    if (gCardText.visible != 0 && gCardText.icon != 0 && gCardText.phase != 0) {
        func_020286f0(1);
        func_0202d568(0x35, -1, 0, 1);
    }
}
