#include "game/ov011_shared.h"

struct SoundEntry;

extern Ov011_0227906c data_ov011_0227906c;
extern Ov011_0226d06c data_ov011_0226d06c;

extern void func_ov011_02261b9c(void);

void func_ov011_022615f0(void) {
    Ov011_0226d06c *data = &data_ov011_0226d06c;
    int index = data_ov011_0227906c.unk9f4_16;

    do {
        if (index < 5) {
            index++;
        } else {
            index = 1;
        }
    } while (index == data->unkc9f4_16 || data->unkc9f8[index - 1] == 0);
    data->unkc9ec_24 = index;
    func_ov011_02261b9c();
    Sound_PlayEffect(0x3a, -1, 0, 1);
}
