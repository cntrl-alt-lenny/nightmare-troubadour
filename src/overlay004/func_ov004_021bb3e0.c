#include "game/ov004_shared.h"

#define REG_SWAP_BUFFERS (*(volatile u32 *)0x04000540)

extern Ov004_021bed30 data_ov004_021bed30;
extern Ov004_021bdaa8 data_ov004_021beda4;
extern Ov004_021bedd4 data_ov004_021bedd4;
extern u32 data_02067c84;
extern u32 data_02093e54;

extern int func_ov004_021bcea4(Ov004_021bb7d0 *self);
extern int func_ov004_021bda0c(Ov004_021bd310 *self);
extern int func_ov004_021bdb74(Ov004_021bedd4 *self);
extern void func_0200b2dc(void);
extern int func_ov004_021bce9c(void *self);
extern int func_ov004_021bda04(void *self);
extern int func_ov004_021bdb44(Ov004_021bedd4 *self);
extern void func_0200aec4(void);

int func_ov004_021bb3e0(void) {
    int first;
    int second;

    first = func_ov004_021bcea4((Ov004_021bb7d0 *)&data_ov004_021bed30);
    second = func_ov004_021bda0c((Ov004_021bd310 *)&data_ov004_021beda4);
    func_ov004_021bdb74(&data_ov004_021bedd4);
    ScriptPlayer_Update();
    func_0200b2dc();
    func_ov004_021bce9c(&data_ov004_021bed30);
    func_ov004_021bda04(&data_ov004_021beda4);
    func_ov004_021bdb44(&data_ov004_021bedd4);
    ScriptPlayer_Draw();
    func_0200aec4();
    REG_SWAP_BUFFERS = (data_02067c84 << 1) | data_02093e54;
    if (first == 0 && second == 0) {
        return 1;
    }
    return 0;
}
