#include "game/ov000_shared.h"

extern Ov000_0225cf5c data_ov000_0225cf5c;
extern void func_ov000_021c0f28(void);
extern void func_ov000_021c0edc(void);
extern void func_ov000_021c10fc(u32 open);

void func_ov000_021c0028(void) {
    data_ov000_0225cf5c.unk12c_2 = 3;
    func_ov000_021c0f28();
    func_ov000_021c0edc();
    data_ov000_0225cf5c.unk9c = 0;
    func_ov000_021c10fc(0);
}
