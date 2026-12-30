#include "../game/ov005_shared.h"
#include "../game/ov000_core.h"

extern int func_ov005_021bba8c(Ov005_021c087c *self);

extern u32 data_02067044;
extern u32 data_02092594;

extern int func_ov005_021bcf6c(Ov005_021c0a94 *self);
extern int func_ov005_021bd5d0(Ov005_021bf1e8 *self);
extern int func_ov005_021bdcf0(Ov005_021c0ef4 *self);
extern void func_0200b150(void);
extern int func_ov005_021bba84(void *self);
extern int func_ov005_021bcf64(void *self);
extern int func_ov005_021bd5c8(void *self);
extern int func_ov005_021bdcc0(void *self);
extern void func_0200ad3c(void);

int func_ov005_021b9340(void) {
    int first;
    int second;

    first = func_ov005_021bba8c(&data_ov005_021be6dc);
    func_ov005_021bcf6c(&data_ov005_021be8f4);
    second = func_ov005_021bd5d0(&data_ov005_021be9c0);
    func_ov005_021bdcf0((Ov005_021c0ef4 *)&data_ov005_021bed54);
    ScriptPlayer_Update();
    func_0200b150();
    func_ov005_021bba84(&data_ov005_021be6dc);
    func_ov005_021bcf64(&data_ov005_021be8f4);
    func_ov005_021bd5c8(&data_ov005_021be9c0);
    func_ov005_021bdcc0(&data_ov005_021bed54);
    ScriptPlayer_Draw();
    func_0200ad3c();
    REG_SWAP_BUFFERS = (data_02067044 << 1) | data_02092594;
    if (first == 0 && second == 0) {
        return 1;
    }
    return 0;
}
