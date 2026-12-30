#include "game/ov000_shared.h"

extern Ov000_0225cf5c data_ov000_0225cf5c;
extern void func_ov000_021c10fc(u32 open);

void func_ov000_021c006c(void) {
    data_ov000_0225cf5c.unk12c_2 = 1;
    func_ov000_021c10fc(1);
}
