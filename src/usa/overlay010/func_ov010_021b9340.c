#include "../game/ov010_shared.h"
#include "../game/ov000_core.h"

extern char data_ov010_021bda1c[];
extern u32 data_02067044;
extern u32 data_02092594;

extern int func_ov010_021bc1e4(void *self);
extern int func_ov010_021bc948(Ov010_021bea8c *self);
extern int func_ov010_021bd2f8(Ov010_021bf204 *self);
extern void func_0200b150(void);
extern int func_ov010_021bc1dc(void *self);
extern int func_ov010_021bc940(void *self);
extern int func_ov010_021bd2c8(Ov010_021bf204 *self);
extern void func_0200ad3c(void);

int func_ov010_021b9340(void) {
    int first;
    int second;

    first = func_ov010_021bc1e4(data_ov010_021bda1c);
    second = func_ov010_021bc948(&data_ov010_021be624);
    func_ov010_021bd2f8(&data_ov010_021be650);
    ScriptPlayer_Update();
    func_0200b150();
    func_ov010_021bc1dc(data_ov010_021bda1c);
    func_ov010_021bc940(&data_ov010_021be624);
    func_ov010_021bd2c8(&data_ov010_021be650);
    ScriptPlayer_Draw();
    func_0200ad3c();
    REG_SWAP_BUFFERS = (data_02067044 << 1) | data_02092594;
    if (first == 0 && second == 0) {
        return 1;
    }
    return 0;
}
