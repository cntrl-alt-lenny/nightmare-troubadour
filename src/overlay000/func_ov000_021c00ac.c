#include "game/ov000_shared.h"

extern Ov000_0225cf5c data_ov000_0225cf5c;

int func_ov000_021c00ac(void) {
    Ov000_0225cf5c *story = &data_ov000_0225cf5c;
    return data_ov000_0225cf5c.phase != 0 && story->phase != 0xff;
}
