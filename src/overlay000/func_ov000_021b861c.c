#include "game/ov000_shared.h"

extern Ov000_0225a7fc data_ov000_0225a7fc;
extern Ov000Work data_ov000_0225a6fc;
extern void func_ov000_021b86fc(int arg0);
extern void func_ov000_021b8668(int arg0, int arg1, int arg2);
extern void func_ov000_021b88e8(Ov000Work *arg0);

void func_ov000_021b861c(int arg0, int arg1, int arg2) {
    func_ov000_021b86fc(1);
    func_ov000_021b8668(arg0, arg1, arg2);
    data_ov000_0225a7fc.unk3e = 0;
    func_ov000_021b88e8(&data_ov000_0225a6fc);
}
