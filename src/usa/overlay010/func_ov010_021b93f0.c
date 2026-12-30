#include "../game/ov010_shared.h"

extern char data_ov010_021bda1c[];
extern int func_ov010_021bc428(Ov010_021bbeb0 *handle);
extern int func_ov010_021bc9f8(void **handle);
extern int func_ov010_021bd5a4(Ov010_021bf204 *handle);
extern int func_0201f124(void);
extern void func_02026928(void);
extern void func_02026d7c(void);
extern void func_02027a2c(void);
extern void func_02005b0c(void);
extern void func_020073dc(void);

int func_ov010_021b93f0(void) {
    func_ov010_021bc428((Ov010_021bbeb0 *)data_ov010_021bda1c);
    func_ov010_021bc9f8((void **)&data_ov010_021be624);
    func_ov010_021bd5a4((Ov010_021bf204 *)&data_ov010_021be650);
    func_0201f124();
    func_02026928();
    func_02026d7c();
    func_02027a2c();
    func_02005b0c();
    func_020073dc();
    return 1;
}
