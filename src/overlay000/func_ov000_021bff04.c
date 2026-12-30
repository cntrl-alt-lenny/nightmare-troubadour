#include "game/ov000_shared.h"

extern Ov000_0225cf3c data_ov000_0225cf3c;

void func_ov000_021bff04(int arg0, int arg1, int arg2) {
    Ov000_0225cf3c *background = &data_ov000_0225cf3c;

    if (background->unk14_20 == arg1 && background->unk14_12 == arg0 && background->unk14_25 == arg2) {
        return;
    }
    background->unk14_0 = 1;
    background->unk14_4 = 0;
    background->unk14_12 = (u8)arg0;
    background->unk14_20 = (u8)arg1;
    background->unk14_25 = (u8)arg2;
}
