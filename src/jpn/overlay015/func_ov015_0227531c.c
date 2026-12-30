#include "../game/scene2d.h"

extern struct SoundEntry *func_0202d528(int sound, int slot, int value, int flags);

struct SoundEntry;

extern void func_ov015_0227652c(int value);
extern void func_ov015_02276574(void);

int func_ov015_0227531c(void) {
    func_ov015_0227652c(5);
    func_ov015_02276574();
    func_0202d528(0x3a, -1, 0, 1);
    return 1;
}
