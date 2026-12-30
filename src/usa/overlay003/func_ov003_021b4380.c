#include "../game/main_shared.h"
#include "../game/ov003_shared.h"
#include "../game/ov000_core.h"

extern char data_ov003_021b8670[];
extern u32 data_02067044;
extern u32 data_02092594;
extern int func_ov003_021b4de8(Ov003_021b6be8 *self);
extern int func_ov003_021b5bbc(Ov003_021bb224 *self);
extern void func_0200b150(void);
extern int func_ov003_021b4de0(void *self);
extern int func_ov003_021b5b70(Ov003_021bb224 *self);
extern void func_0200ad3c(void);

int func_ov003_021b4380(void) {
    func_ov003_021b4de8((Ov003_021b6be8 *)data_ov003_021b8670);
    func_ov003_021b5bbc((Ov003_021bb224 *)&data_ov003_021b9184);
    ScriptPlayer_Update();
    func_0200b150();
    func_ov003_021b4de0(data_ov003_021b8670);
    func_ov003_021b5b70(&data_ov003_021b9184);
    ScriptPlayer_Draw();
    func_0200ad3c();
    REG_SWAP_BUFFERS = (data_02067044 << 1) | data_02092594;
    return data_020933a0.unk44 & 8;
}
