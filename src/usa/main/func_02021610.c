#include <nitro/io.h>
#include "../game/script_lights.h"
#include "../game/script_objects.h"

extern const LightIds data_02068d70;

int func_02021610(ScriptLightSet *set) {
    LightIds ids = data_02068d70;
    int i;
    ScriptLight *light = set->lights;

    for (i = 0; i < 4; i++, light++) {
        REG_LIGHT_VECTOR = ((light->x >> 3) & 0x3ff) |
            (((light->y >> 3) & 0x3ff) << 10) |
            (((light->z >> 3) & 0x3ff) << 20) | (ids.id[i] << 30);
        REG_LIGHT_COLOR = light->colour | (ids.id[i] << 30);
    }
    return 1;
}
