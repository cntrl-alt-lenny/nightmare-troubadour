#include "../game/ov006_shared.h"
#include "../game/shared_scene.h"

extern u32 data_02096374[];

extern void func_02011de4(int id, int value);
extern int func_ov006_021bc574(Ov006_021bb7dc *self);
extern int func_ov006_021bcee0(Ov006_021c03f4 *self);
extern int func_0201f124(void);
extern void func_02026c0c(void);
extern void func_02026d7c(void);
extern void func_02027a2c(void);
extern void func_02005b0c(void);
extern void func_020073dc(void);

int func_ov006_021b938c(void) {
    if (data_ov006_021be3f0.unk18 == 1) {
        int id = data_ov006_021be3f0.unk1C;
        int value = data_ov006_021be3f0.unk20;

        func_02011de4(id, (data_02096374[id / 32] & (1u << (id % 32))) ? 0 : value + 1);
        gSharedState.result = 1;
    } else {
        gSharedState.result = 0;
    }
    func_ov006_021bc574(&data_ov006_021be3f0);
    func_ov006_021bcee0(&data_ov006_021be474);
    func_0201f124();
    func_02026c0c();
    func_02026d7c();
    func_02027a2c();
    func_02005b0c();
    func_020073dc();
    return 1;
}
