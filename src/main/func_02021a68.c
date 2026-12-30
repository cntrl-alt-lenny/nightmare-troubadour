#include "game/memory_clear.h"
#include "game/script_objects.h"

typedef struct {
    const void *unk0;
    char pad4[0x84];
} ScriptLightSetView;

extern ScriptLightSetView data_02190a0c[1];
extern int Script_ResetLights(ScriptLightSet *o);

ScriptLightSetView *func_02021a68(const void *value) {
    ScriptLightSetView *pool = data_02190a0c;
    int i;

    for (i = 0; i < 1; i++) {
        if (pool[i].unk0 == 0) {
            break;
        }
    }
    if (i == 1) {
        return 0;
    }
    MI_CpuFill32(&pool[i], 0.0f, sizeof(ScriptLightSetView));
    pool[i].unk0 = value;
    Script_ResetLights((ScriptLightSet *)&pool[i]);
    return &pool[i];
}
