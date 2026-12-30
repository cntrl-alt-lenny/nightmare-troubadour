#include "game/ov000_shared.h"

extern Ov000_0225cf5c data_ov000_0225cf5c;

void func_ov000_021c09bc(u32 arg0, char *arg1, char *arg2) {
    data_ov000_0225cf5c.unk131 = 1;
    data_ov000_0225cf5c.unk12c_0 = arg0;
    data_ov000_0225cf5c.unk11c = arg1;
    data_ov000_0225cf5c.unk120 = arg2;
    data_ov000_0225cf5c.choice = 0;
}
