#include "../game/main_shared.h"
#include "../game/ov003_shared.h"
#include "../game/ov000_core.h"

extern char data_ov003_021b8490[];
extern u32 data_02067004;
extern u32 data_02092534;
extern int func_ov003_021b4ce8(Ov003_021b6be8 *self);
extern int func_ov003_021b5a34(Ov003_021bb224 *self);
extern void func_0200b11c(void);
extern int func_ov003_021b4ce0(void *self);
extern int func_ov003_021b59fc(Ov003_021bb224 *self);
extern void func_0200ad08(void);

int func_ov003_021b4280(void) {
    func_ov003_021b4ce8((Ov003_021b6be8 *)data_ov003_021b8490);
    func_ov003_021b5a34((Ov003_021bb224 *)&data_ov003_021b8fa4);
    ScriptPlayer_Update();
    func_0200b11c();
    func_ov003_021b4ce0(data_ov003_021b8490);
    func_ov003_021b59fc(&data_ov003_021b8fa4);
    ScriptPlayer_Draw();
    func_0200ad08();
    REG_SWAP_BUFFERS = (data_02067004 << 1) | data_02092534;
    return data_02093340.unk44 & 8;
}
