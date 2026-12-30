#include "game/ov008_shared.h"

#define REG_SWAP_BUFFERS (*(volatile u32 *)0x04000540)

extern Ov008_021b6980 data_ov008_021b6f70;
extern u32 data_02067c84;
extern u32 data_02093e54;

extern int func_ov008_021b6be8(Ov008_021b6980 *);
extern int func_ov008_021b6be0(void *self);
extern void func_0200b2dc(void);
extern void func_0200aec4(void);

int func_ov008_021b6420(void) {
    int result = func_ov008_021b6be8(&data_ov008_021b6f70);

    ScriptPlayer_Update();
    func_0200b2dc();
    func_ov008_021b6be0(&data_ov008_021b6f70);
    ScriptPlayer_Draw();
    func_0200aec4();
    REG_SWAP_BUFFERS = (data_02067c84 << 1) | data_02093e54;
    return result == 0;
}
