#include "game/ov000_shared.h"

extern Ov000Work data_ov000_0225a6fc;
extern void func_ov000_021b8220(void);
extern void func_ov000_021b88e8(Ov000Work *arg0);
extern void func_ov000_021b8738(Ov000Work *arg0);

void func_ov000_021b81f4(void) {
    func_ov000_021b8220();
    func_ov000_021b88e8(&data_ov000_0225a6fc);
    func_ov000_021b8738(&data_ov000_0225a6fc);
}
