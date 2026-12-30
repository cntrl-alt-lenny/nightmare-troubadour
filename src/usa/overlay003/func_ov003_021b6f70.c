#include "../game/main_shared.h"
#include "../game/ov003_shared.h"

extern int func_ov003_021b765c(Ov003_021bb3a8 *holder);
extern int func_ov003_021b7654(void *self);

int func_ov003_021b6f70(void) {
    func_ov003_021b765c(&data_ov003_021b9308);
    ScriptPlayer_Update();
    func_ov003_021b7654(&data_ov003_021b9308);
    ScriptPlayer_Draw();
    return data_020933a0.unk44 & 8;
}
