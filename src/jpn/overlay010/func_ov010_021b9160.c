#include "../game/ov010_shared.h"
#include "../game/ov000_core.h"

extern char data_ov010_021bd7fc[];
extern u32 data_02067004;
extern u32 data_02092534;

extern int func_ov010_021bbfd4(void *self);
extern int func_ov010_021bc738(Ov010_021bea8c *self);
extern int func_ov010_021bd0e8(Ov010_021bf204 *self);
extern void func_0200b11c(void);
extern int func_ov010_021bbfcc(void *self);
extern int func_ov010_021bc730(void *self);
extern int func_ov010_021bd0b8(Ov010_021bf204 *self);
extern void func_0200ad08(void);

int func_ov010_021b9160(void) {
    int first;
    int second;

    first = func_ov010_021bbfd4(data_ov010_021bd7fc);
    second = func_ov010_021bc738(&data_ov010_021be404);
    func_ov010_021bd0e8(&data_ov010_021be430);
    ScriptPlayer_Update();
    func_0200b11c();
    func_ov010_021bbfcc(data_ov010_021bd7fc);
    func_ov010_021bc730(&data_ov010_021be404);
    func_ov010_021bd0b8(&data_ov010_021be430);
    ScriptPlayer_Draw();
    func_0200ad08();
    REG_SWAP_BUFFERS = (data_02067004 << 1) | data_02092534;
    if (first == 0 && second == 0) {
        return 1;
    }
    return 0;
}
