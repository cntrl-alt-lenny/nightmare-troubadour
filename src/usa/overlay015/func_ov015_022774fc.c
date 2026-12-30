#include "../game/scene2d.h"

extern struct SoundEntry *func_0202d568(int sound, int slot, int value, int flags);

struct SoundEntry;

extern void func_ov015_0227870c(int value);
extern void func_ov015_02278754(void);

int func_ov015_022774fc(void) {
    func_ov015_0227870c(5);
    func_ov015_02278754();
    func_0202d568(0x3a, -1, 0, 1);
    return 1;
}
