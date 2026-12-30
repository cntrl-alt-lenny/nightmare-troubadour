#include "../game/ov006_shared.h"
#include "../game/shared_scene.h"

extern u32 data_02096314[];

extern void func_02011d9c(int id, int value);
extern int func_ov006_021bc360(Ov006_021bb7dc *self);
extern int func_ov006_021bcccc(Ov006_021c03f4 *self);
extern int func_0201f0dc(void);
extern void func_02026bc4(void);
extern void func_02026d34(void);
extern void func_020279e4(void);
extern void func_02005adc(void);
extern void func_020073ac(void);

int func_ov006_021b91ac(void) {
    if (data_ov006_021be1f0.unk18 == 1) {
        int id = data_ov006_021be1f0.unk1C;
        int value = data_ov006_021be1f0.unk20;

        func_02011d9c(id, (data_02096314[id / 32] & (1u << (id % 32))) ? 0 : value + 1);
        gSharedState.result = 1;
    } else {
        gSharedState.result = 0;
    }
    func_ov006_021bc360(&data_ov006_021be1f0);
    func_ov006_021bcccc(&data_ov006_021be274);
    func_0201f0dc();
    func_02026bc4();
    func_02026d34();
    func_020279e4();
    func_02005adc();
    func_020073ac();
    return 1;
}
