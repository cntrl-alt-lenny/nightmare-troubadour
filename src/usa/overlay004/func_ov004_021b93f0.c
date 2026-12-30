#include "../game/ov004_shared.h"
#include "../game/save.h"
#include "../game/shared_scene.h"

extern void func_0202730c(int id, int count);
extern void func_02027390(int id, int count);
extern int func_ov004_021bb068(void **handle);
extern int func_ov004_021bb978(Ov004_021bd310 *self);
extern int func_ov004_021bbb5c(Ov004_021bedd4 *self);
extern int func_0201f124(void);
extern void func_02026d7c(void);
extern void func_02027a2c(void);
extern void func_02005b0c(void);
extern void func_020073dc(void);

int func_ov004_021b93f0(void) {
    Ov004_021bb7d0 *work = &data_ov004_021bcbd0;
    int state = work->unkC;

    if (state == 1) {
        int id = work->unk10;
        int rest;

        func_0202730c(id, 1);
        func_02027390(id, 1);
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
    func_ov004_021bb068((void **)&data_ov004_021bcbd0);
    func_ov004_021bb978(&data_ov004_021bcc44);
    func_ov004_021bbb5c(&data_ov004_021bcc74);
    func_0201f124();
    func_02026d7c();
    func_02027a2c();
    func_02005b0c();
    func_020073dc();
    return 1;
}
