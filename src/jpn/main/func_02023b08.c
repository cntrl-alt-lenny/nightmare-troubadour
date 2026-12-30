#include "../game/script_objects.h"
#include <nitro/mi.h>

ScriptModel *func_02023b08(const void *commands) {
    ScriptModel *models = data_0218f0d4.models;
    int i;

    for (i = 0; i < 0x80; i++) {
        if (models[i].state.commands == 0) {
            break;
        }
    }
    if (i == 0x80) {
        return 0;
    }
    {
        ScriptModel *model = &models[i];

        MI_CpuClear32(model, sizeof(*model));
        models[i].state.commands = commands;
        return model;
    }
}
