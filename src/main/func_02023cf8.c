#include "game/memory_clear.h"

typedef struct {
    const void *unk0;
    char pad4[0x164];
} ScriptModel;

extern ScriptModel data_02190a94[0x80];

ScriptModel *func_02023cf8(const void *commands) {
    ScriptModel *models = data_02190a94;
    int i;

    for (i = 0; i < 0x80; i++) {
        if (models[i].unk0 == 0) {
            break;
        }
    }
    if (i == 0x80) {
        return 0;
    }
    {
        ScriptModel *model = &models[i];

        MI_CpuClear32(model, sizeof(*model));
        models[i].unk0 = commands;
        return model;
    }
}
