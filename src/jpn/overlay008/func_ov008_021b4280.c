#include "../game/ov008_shared.h"
#include "../game/ov000_core.h"

extern u32 data_02067004;
extern u32 data_02092534;

extern int func_ov008_021b49dc(Ov008_021b6980 *);
extern int func_ov008_021b49d4(void *self);
extern void func_0200b11c(void);
extern void func_0200ad08(void);

int func_ov008_021b4280(void) {
    int result = func_ov008_021b49dc(&data_ov008_021b5154);

    ScriptPlayer_Update();
    func_0200b11c();
    func_ov008_021b49d4(&data_ov008_021b5154);
    ScriptPlayer_Draw();
    func_0200ad08();
    REG_SWAP_BUFFERS = (data_02067004 << 1) | data_02092534;
    return result == 0;
}
