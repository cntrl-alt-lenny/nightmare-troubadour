#include "game/ov009_shared.h"

extern Ov009_021b6954 data_ov009_021b6954;

extern int func_ov009_021b679c(Ov009_021b6954 *holder);
extern int func_ov009_021b6794(void *self);

int func_ov009_021b6420(void) {
    int running = func_ov009_021b679c(&data_ov009_021b6954);

    ScriptPlayer_Update();
    func_ov009_021b6794(&data_ov009_021b6954);
    ScriptPlayer_Draw();
    return running == 0;
}
