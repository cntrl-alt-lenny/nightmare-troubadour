#include "../game/ov011_shared.h"

extern struct SoundEntry *func_0202d528(int sound, int slot, int value, int flags);

struct SoundEntry;

extern void func_ov011_022769dc(void);

void func_ov011_02276430(void) {
    Ov011_0226d06c *data = &data_ov011_02281ccc;
    int index = data_ov011_0228dccc.unk9f4_16;

    do {
        if (index < 5) {
            index++;
        } else {
            index = 1;
        }
    } while (index == data->unkc9f4_16 || data->unkc9f8[index - 1] == 0);
    data->unkc9ec_24 = index;
    func_ov011_022769dc();
    func_0202d528(0x3a, -1, 0, 1);
}
