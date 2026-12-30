#include "game/ov000_shared.h"

extern void func_ov000_021c0f28(void);
extern void func_ov000_021c0edc(void);
extern void func_ov000_021c10fc(u32 open);

void func_ov000_021c0028(void) {
    data_ov000_0225cf5c.phase = 3;
    func_ov000_021c0f28();
    func_ov000_021c0edc();
    data_ov000_0225cf5c.unk74.rest = 0;
    func_ov000_021c10fc(0);
}
