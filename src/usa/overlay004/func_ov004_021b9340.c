#include "../game/ov004_shared.h"
#include "../game/ov000_core.h"

extern u32 data_02067044;
extern u32 data_02092594;

extern int func_ov004_021badb8(Ov004_021bb7d0 *self);
extern int func_ov004_021bb8dc(Ov004_021bd310 *self);
extern int func_ov004_021bba44(Ov004_021bedd4 *self);
extern void func_0200b150(void);
extern int func_ov004_021badb0(void *self);
extern int func_ov004_021bb8d4(void *self);
extern int func_ov004_021bba14(Ov004_021bedd4 *self);
extern void func_0200ad3c(void);

int func_ov004_021b9340(void) {
    int first;
    int second;

    first = func_ov004_021badb8(&data_ov004_021bcbd0);
    second = func_ov004_021bb8dc(&data_ov004_021bcc44);
    func_ov004_021bba44(&data_ov004_021bcc74);
    ScriptPlayer_Update();
    func_0200b150();
    func_ov004_021badb0(&data_ov004_021bcbd0);
    func_ov004_021bb8d4(&data_ov004_021bcc44);
    func_ov004_021bba14(&data_ov004_021bcc74);
    ScriptPlayer_Draw();
    func_0200ad3c();
    REG_SWAP_BUFFERS = (data_02067044 << 1) | data_02092594;
    if (first == 0 && second == 0) {
        return 1;
    }
    return 0;
}
