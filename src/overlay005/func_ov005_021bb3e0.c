#include "game/ov005_shared.h"

#define REG_SWAP_BUFFERS (*(volatile u32 *)0x04000540)

extern Ov005_021c087c data_ov005_021c087c;
extern Ov005_021c0a94 data_ov005_021c0a94;
extern char data_ov005_021c0b60[];
extern Ov005_021c0ef4 data_ov005_021c0ef4;
extern u32 data_02067c84;
extern u32 data_02093e54;

extern int func_ov005_021bdb54(void *self);
extern int func_ov005_021bf088(Ov005_021c0a94 *self);
extern int func_ov005_021bf6ec(Ov005_021bf1e8 *self);
extern int func_ov005_021bfe3c(Ov005_021c0ef4 *self);
extern void func_0200b2dc(void);
extern int func_ov005_021bdb4c(void *self);
extern int func_ov005_021bf080(void *self);
extern int func_ov005_021bf6e4(void *self);
extern int func_ov005_021bfe0c(void *self);
extern void func_0200aec4(void);

int func_ov005_021bb3e0(void) {
    int first;
    int second;

    first = func_ov005_021bdb54(&data_ov005_021c087c);
    func_ov005_021bf088(&data_ov005_021c0a94);
    second = func_ov005_021bf6ec((Ov005_021bf1e8 *)data_ov005_021c0b60);
    func_ov005_021bfe3c((Ov005_021c0ef4 *)&data_ov005_021c0ef4);
    ScriptPlayer_Update();
    func_0200b2dc();
    func_ov005_021bdb4c(&data_ov005_021c087c);
    func_ov005_021bf080(&data_ov005_021c0a94);
    func_ov005_021bf6e4(data_ov005_021c0b60);
    func_ov005_021bfe0c(&data_ov005_021c0ef4);
    ScriptPlayer_Draw();
    func_0200aec4();
    REG_SWAP_BUFFERS = (data_02067c84 << 1) | data_02093e54;
    if (first == 0 && second == 0) {
        return 1;
    }
    return 0;
}
