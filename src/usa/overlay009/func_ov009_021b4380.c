#include "../game/ov009_shared.h"

extern int func_ov009_021b46fc(Ov009_021b6954 *holder);
extern int func_ov009_021b46f4(void *self);

int func_ov009_021b4380(void) {
    int running = func_ov009_021b46fc(&data_ov009_021b48b4);

    ScriptPlayer_Update();
    func_ov009_021b46f4(&data_ov009_021b48b4);
    ScriptPlayer_Draw();
    return running == 0;
}
