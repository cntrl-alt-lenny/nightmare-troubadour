#include "../game/ov000_shared.h"

extern void func_ov000_021b6550(int arg0);
extern void func_ov000_021b64bc(int arg0, int arg1, int arg2);
extern void func_ov000_021b673c(Ov000Work *arg0);

void func_ov000_021b6470(int arg0, int arg1, int arg2) {
    func_ov000_021b6550(1);
    func_ov000_021b64bc(arg0, arg1, arg2);
    data_ov000_0226f67c.unk3e = 0;
    func_ov000_021b673c(&data_ov000_0226f57c);
}
