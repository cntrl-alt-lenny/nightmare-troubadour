#include "../game/ov003_shared.h"

extern int func_ov003_021b7528(void **script);
extern int func_0201f0dc(void);
extern void func_02005adc(void);
extern void func_020073ac(void);

int func_ov003_021b6e04(void) {
    func_ov003_021b7528((void **)&data_ov003_021b9128.script);
    func_0201f0dc();
    func_02005adc();
    func_020073ac();
    return 1;
}
