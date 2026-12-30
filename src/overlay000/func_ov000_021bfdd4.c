#include "game/ov000_shared.h"

int func_ov000_021bfdd4(void) {
    Ov000_0225cf3c *background = &data_ov000_0225cf3c;
    int i = 1;

    while (background->unk14_12 != data_ov000_021c7c14[i].unk0 ||
           background->unk14_20 != data_ov000_021c7c14[i].unk1) {
        i++;
    }
    return i;
}
