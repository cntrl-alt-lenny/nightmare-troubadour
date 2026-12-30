#include "../game/ov008_shared.h"
#include "../game/ov000_core.h"

extern u32 data_02067044;
extern u32 data_02092594;

extern int func_ov008_021b4adc(Ov008_021b6980 *);
extern int func_ov008_021b4ad4(void *self);
extern void func_0200b150(void);
extern void func_0200ad3c(void);

int func_ov008_021b4380(void) {
    int result = func_ov008_021b4adc(&data_ov008_021b5254);

    ScriptPlayer_Update();
    func_0200b150();
    func_ov008_021b4ad4(&data_ov008_021b5254);
    ScriptPlayer_Draw();
    func_0200ad3c();
    REG_SWAP_BUFFERS = (data_02067044 << 1) | data_02092594;
    return result == 0;
}
