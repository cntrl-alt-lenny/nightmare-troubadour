#include "../game/script_objects.h"
#include <nitro/mi.h>

typedef unsigned char u8;
typedef unsigned short u16;
extern int func_020225f0(ScriptModel *model);

int func_02022b9c(ScriptModel *model, const ScriptMeshData *mesh) {
    ScriptObjectState saved;
    int i;

    saved = model->state;
    MI_CpuClear32(model, sizeof(*model));
    model->state = saved;
    model->mesh = *mesh;
    model->pos = mesh->pos;
    model->rot.x = 0;
    model->rot.y = 0;
    model->rot.z = 0;
    model->scale.x = 0x1000;
    model->scale.y = 0x1000;
    model->scale.z = 0x1000;
    model->alpha.x = 0x1f0;
    model->alpha.y = 0;
    model->alpha.z = 0;
    model->isMesh = 1;
    model->visible = 1;
    model->active = 1;
    model->whiteDiffuse = 0;
    model->lightMask = 15;
    for (i = 0; i < 6; i++) {
        model->motions[i].slot = -1;
        model->motions[i].active = 0;
    }
    func_020225f0(model);
    return 1;
}
