#include "../game/ov010_shared.h"

extern char data_ov010_021bd7fc[];
extern int func_ov010_021bc218(Ov010_021bbeb0 *handle);
extern int func_ov010_021bc7e8(void **handle);
extern int func_ov010_021bd394(Ov010_021bf204 *handle);
extern int func_0201f0dc(void);
extern void func_020268e0(void);
extern void func_02026d34(void);
extern void func_020279e4(void);
extern void func_02005adc(void);
extern void func_020073ac(void);

int func_ov010_021b9210(void) {
    func_ov010_021bc218((Ov010_021bbeb0 *)data_ov010_021bd7fc);
    func_ov010_021bc7e8((void **)&data_ov010_021be404);
    func_ov010_021bd394((Ov010_021bf204 *)&data_ov010_021be430);
    func_0201f0dc();
    func_020268e0();
    func_02026d34();
    func_020279e4();
    func_02005adc();
    func_020073ac();
    return 1;
}
