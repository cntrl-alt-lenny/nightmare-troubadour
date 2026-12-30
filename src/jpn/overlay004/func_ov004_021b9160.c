#include "../game/ov004_shared.h"
#include "../game/ov000_core.h"

extern u32 data_02067004;
extern u32 data_02092534;

extern int func_ov004_021babd8(Ov004_021bb7d0 *self);
extern int func_ov004_021bb6fc(Ov004_021bd310 *self);
extern int func_ov004_021bb864(Ov004_021bedd4 *self);
extern void func_0200b11c(void);
extern int func_ov004_021babd0(void *self);
extern int func_ov004_021bb6f4(void *self);
extern int func_ov004_021bb834(Ov004_021bedd4 *self);
extern void func_0200ad08(void);

int func_ov004_021b9160(void) {
    int first;
    int second;

    first = func_ov004_021babd8(&data_ov004_021bc9f0);
    second = func_ov004_021bb6fc(&data_ov004_021bca64);
    func_ov004_021bb864(&data_ov004_021bca94);
    ScriptPlayer_Update();
    func_0200b11c();
    func_ov004_021babd0(&data_ov004_021bc9f0);
    func_ov004_021bb6f4(&data_ov004_021bca64);
    func_ov004_021bb834(&data_ov004_021bca94);
    ScriptPlayer_Draw();
    func_0200ad08();
    REG_SWAP_BUFFERS = (data_02067004 << 1) | data_02092534;
    if (first == 0 && second == 0) {
        return 1;
    }
    return 0;
}
