#include "../game/ov000_shared.h"

int func_ov000_021bdc2c(void) {
    Ov000_0225cf3c *background = &data_ov000_02271dbc;
    int i = 1;

    while (background->unk14_12 != data_ov000_021c57bc[i].unk0 ||
           background->unk14_20 != data_ov000_021c57bc[i].unk1) {
        i++;
    }
    return i;
}
