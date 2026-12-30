#include "../game/ov011_shared.h"

extern struct SoundEntry *func_0202d568(int sound, int slot, int value, int flags);

struct SoundEntry;

extern void func_ov011_02278bbc(void);

void func_ov011_02278610(void) {
    Ov011_0226d06c *data = &data_ov011_02283eac;
    int index = data_ov011_0228feac.unk9f4_16;

    do {
        if (index < 5) {
            index++;
        } else {
            index = 1;
        }
    } while (index == data->unkc9f4_16 || data->unkc9f8[index - 1] == 0);
    data->unkc9ec_24 = index;
    func_ov011_02278bbc();
    func_0202d568(0x3a, -1, 0, 1);
}
