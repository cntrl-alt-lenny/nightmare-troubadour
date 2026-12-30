#include "game/main_shared.h"
#include "game/ov003_shared.h"

extern Ov003_021bb3a8 data_ov003_021bb3a8;
extern Main_02094c60 data_02094c60;
extern int func_ov003_021b96fc(Ov003_021bb3a8 *holder);
extern int func_ov003_021b96f4(void *self);

int func_ov003_021b9010(void) {
    func_ov003_021b96fc(&data_ov003_021bb3a8);
    ScriptPlayer_Update();
    func_ov003_021b96f4(&data_ov003_021bb3a8);
    ScriptPlayer_Draw();
    return data_02094c60.unk44 & 8;
}
