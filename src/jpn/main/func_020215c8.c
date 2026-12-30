#include <nitro/io.h>
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id[4];
} LightIds;

typedef struct {
    short x, y, z;
    u16 colour;
} ScriptLight;

typedef struct {
    char pad0[0x68];
    ScriptLight lights[4];
} ScriptLightSet;

extern const LightIds data_02068d30;

int func_020215c8(ScriptLightSet *set) {
    LightIds ids = data_02068d30;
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
