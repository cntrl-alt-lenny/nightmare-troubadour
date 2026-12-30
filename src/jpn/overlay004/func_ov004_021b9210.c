#include "../game/ov004_shared.h"
#include "../game/save.h"
#include "../game/shared_scene.h"

extern void func_020272c4(int id, int count);
extern void func_02027348(int id, int count);
extern int func_ov004_021bae88(void **handle);
extern int func_ov004_021bb798(Ov004_021bd310 *self);
extern int func_ov004_021bb97c(Ov004_021bedd4 *self);
extern int func_0201f0dc(void);
extern void func_02026d34(void);
extern void func_020279e4(void);
extern void func_02005adc(void);
extern void func_020073ac(void);

int func_ov004_021b9210(void) {
    Ov004_021bb7d0 *work = &data_ov004_021bc9f0;
    int state = work->unkC;

    if (state == 1) {
        int id = work->unk10;
        int rest;

        func_020272c4(id, 1);
        func_02027348(id, 1);
        rest = gSave.points - 1000;
        if (rest < 0) {
            rest = 0;
        }
        gSave.points = rest;
        gSharedState.result = 0;
    } else if (state == 3) {
        gSharedState.result = 1;
    } else {
        gSharedState.result = 0;
    }
    func_ov004_021bae88((void **)&data_ov004_021bc9f0);
    func_ov004_021bb798(&data_ov004_021bca64);
    func_ov004_021bb97c(&data_ov004_021bca94);
    func_0201f0dc();
    func_02026d34();
    func_020279e4();
    func_02005adc();
    func_020073ac();
    return 1;
}
