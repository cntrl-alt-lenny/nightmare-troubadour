#include "game/ov000_shared.h"

extern Ov000_0225cf3c data_ov000_0225cf3c;

int func_ov000_021bfff4(void) {
    Ov000_0225cf3c *background = &data_ov000_0225cf3c;

    return background->unk14_0 != 0 || background->unk1c != 0;
}
