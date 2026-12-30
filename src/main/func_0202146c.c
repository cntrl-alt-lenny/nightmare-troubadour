#include <nitro/mi.h>
#include "game/script_objects.h"

extern ScriptCamera data_0219093c[1];
extern int func_02020b2c(ScriptCamera *camera);

ScriptCamera *func_0202146c(const void *commands) {
    ScriptCamera *cameras = data_0219093c;
    int i;

    for (i = 0; i < 1; i++) {
        if (cameras[i].state.commands == 0) {
            break;
        }
    }
    if (i == 1) {
        return 0;
    }
    MI_CpuClear32(&cameras[i], sizeof(ScriptCamera));
    cameras[i].state.commands = commands;
    func_02020b2c(&cameras[i]);
    return &cameras[i];
}
