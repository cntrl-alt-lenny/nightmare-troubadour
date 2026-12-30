#include "../game/ov005_shared.h"
#include "../game/ov000_core.h"

extern int func_ov005_021bb8ac(Ov005_021c087c *self);

extern u32 data_02067004;
extern u32 data_02092534;

extern int func_ov005_021bcd8c(Ov005_021c0a94 *self);
extern int func_ov005_021bd3f0(Ov005_021bf1e8 *self);
extern int func_ov005_021bdb10(Ov005_021c0ef4 *self);
extern void func_0200b11c(void);
extern int func_ov005_021bb8a4(void *self);
extern int func_ov005_021bcd84(void *self);
extern int func_ov005_021bd3e8(void *self);
extern int func_ov005_021bdae0(void *self);
extern void func_0200ad08(void);

int func_ov005_021b9160(void) {
    int first;
    int second;

    first = func_ov005_021bb8ac(&data_ov005_021be4fc);
    func_ov005_021bcd8c(&data_ov005_021be714);
    second = func_ov005_021bd3f0(&data_ov005_021be7e0);
    func_ov005_021bdb10((Ov005_021c0ef4 *)&data_ov005_021beb74);
    ScriptPlayer_Update();
    func_0200b11c();
    func_ov005_021bb8a4(&data_ov005_021be4fc);
    func_ov005_021bcd84(&data_ov005_021be714);
    func_ov005_021bd3e8(&data_ov005_021be7e0);
    func_ov005_021bdae0(&data_ov005_021beb74);
    ScriptPlayer_Draw();
    func_0200ad08();
    REG_SWAP_BUFFERS = (data_02067004 << 1) | data_02092534;
    if (first == 0 && second == 0) {
        return 1;
    }
    return 0;
}
