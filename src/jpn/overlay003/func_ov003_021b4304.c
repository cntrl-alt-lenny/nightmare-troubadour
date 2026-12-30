#include "../game/ov003_shared.h"

extern char data_ov003_021b8490[];

extern int func_ov003_021b4d90(void **handle);
extern int func_ov003_021b5bcc(Ov003_021bb224 *);
extern int func_0201f0dc(void);
extern void func_020279e4(void);
extern void func_02005adc(void);
extern void func_020073ac(void);

int func_ov003_021b4304(void) {
    func_ov003_021b4d90((void **)data_ov003_021b8490);
    func_ov003_021b57fc((Ov003_021bb224 *)&data_ov003_021b8fa4, 0);
    func_ov003_021b5bcc((Ov003_021bb224 *)&data_ov003_021b8fa4);
    func_0201f0dc();
    func_020279e4();
    func_02005adc();
    func_020073ac();
    return 1;
}
