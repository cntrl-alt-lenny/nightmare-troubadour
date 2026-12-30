#include "../game/ov009_shared.h"

extern int func_ov009_021b45fc(Ov009_021b6954 *holder);
extern int func_ov009_021b45f4(void *self);

int func_ov009_021b4280(void) {
    int running = func_ov009_021b45fc(&data_ov009_021b47b4);

    ScriptPlayer_Update();
    func_ov009_021b45f4(&data_ov009_021b47b4);
    ScriptPlayer_Draw();
    return running == 0;
}
