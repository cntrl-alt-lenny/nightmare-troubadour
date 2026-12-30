#include "../game/ov000_shared.h"

extern void func_ov000_021b6650(int arg0);
extern void func_ov000_021b65bc(int arg0, int arg1, int arg2);
extern void func_ov000_021b683c(Ov000Work *arg0);

void func_ov000_021b6570(int arg0, int arg1, int arg2) {
    func_ov000_021b6650(1);
    func_ov000_021b65bc(arg0, arg1, arg2);
    data_ov000_0227185c.unk3e = 0;
    func_ov000_021b683c(&data_ov000_0227175c);
}
