#include "../game/ov000_shared.h"

extern void func_ov000_021b6174(void);
extern void func_ov000_021b683c(Ov000Work *arg0);
extern void func_ov000_021b668c(Ov000Work *arg0);

void func_ov000_021b6148(void) {
    func_ov000_021b6174();
    func_ov000_021b683c(&data_ov000_0227175c);
    func_ov000_021b668c(&data_ov000_0227175c);
}
