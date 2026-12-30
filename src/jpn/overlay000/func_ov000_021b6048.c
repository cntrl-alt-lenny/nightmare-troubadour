#include "../game/ov000_shared.h"

extern void func_ov000_021b6074(void);
extern void func_ov000_021b673c(Ov000Work *arg0);
extern void func_ov000_021b658c(Ov000Work *arg0);

void func_ov000_021b6048(void) {
    func_ov000_021b6074();
    func_ov000_021b673c(&data_ov000_0226f57c);
    func_ov000_021b658c(&data_ov000_0226f57c);
}
