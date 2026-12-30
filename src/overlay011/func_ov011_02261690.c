#include "game/ov011_shared.h"

struct SoundEntry;

extern Ov011_0226d06c data_ov011_0226d06c;

extern int func_ov011_02262fe0(void);

void func_ov011_02261690(void) {
    Ov011_0226d06c *data = &data_ov011_0226d06c;
    int index;
    int start;

    if (func_ov011_02262fe0() != 0) {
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
    Sound_PlayEffect(0x35, -1, 0, 1);
}
