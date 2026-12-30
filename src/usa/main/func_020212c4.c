#include <nitro/mi.h>
#include "../game/script_objects.h"

extern ScriptCamera data_0218f07c[1];
extern int func_02020984(ScriptCamera *camera);

ScriptCamera *func_020212c4(const void *commands) {
    ScriptCamera *cameras = data_0218f07c;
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
    func_02020984(&cameras[i]);
    return &cameras[i];
}
