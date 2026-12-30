#include "../game/ov011_shared.h"

extern struct SoundEntry *func_0202d528(int sound, int slot, int value, int flags);

struct SoundEntry;

extern int func_ov011_02277e20(void);

void func_ov011_022764d0(void) {
    Ov011_0226d06c *data = &data_ov011_02281ccc;
    int index;
    int start;

    if (func_ov011_02277e20() != 0) {
        return;
    }
    index = data->unkc9f4_16;
    start = index;
    do {
        if (index < 5) {
            index++;
        } else {
            index = 1;
        }
    } while (index == start || data->unkc9f8[index - 1] == 0);
    data->unkc9f4_16 = index;
    data->unkc9ea = 0;
    data->unkc9ec = 0;
    data->unkc9f4_28 = 1;
    func_0202d528(0x35, -1, 0, 1);
}
