#include "../game/main_shared.h"
#include "../game/ov003_shared.h"

extern int func_ov003_021b74b0(Ov003_021bb3a8 *holder);
extern int func_ov003_021b74a8(void *self);

int func_ov003_021b6dc4(void) {
    func_ov003_021b74b0(&data_ov003_021b9128);
    ScriptPlayer_Update();
    func_ov003_021b74a8(&data_ov003_021b9128);
    ScriptPlayer_Draw();
    return data_02093340.unk44 & 8;
}
