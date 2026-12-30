#include <nitro/mi.h>
#include "../game/script_objects.h"

extern ScriptCamera data_0218ef7c[1];
extern int func_0202093c(ScriptCamera *camera);

ScriptCamera *func_0202127c(const void *commands) {
    ScriptCamera *cameras = data_0218ef7c;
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
    func_0202093c(&cameras[i]);
    return &cameras[i];
}
