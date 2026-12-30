#include "game/memory_clear.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef struct {
    int x, y, z;
} ScriptVec;
typedef struct {
    int unk0[26];
} ScriptObjectState;
typedef struct {
    int unk0[7];
    ScriptVec pos;
    int flags;
} ScriptMeshData;
typedef struct {
    ScriptVec from;
    short slot;
    signed char kind;
    u8 active : 1;
} ScriptMotion;
typedef struct ScriptModel {
    ScriptObjectState state;
    ScriptMeshData mesh;
    char pad94[0x24];
    ScriptVec pos, rot, scale, alpha, shake, brightness;
    ScriptMotion motions[6];
    char pad160[6];
    u16 active : 1;
    u16 isMesh : 1;
    u16 visible : 1;
    u16 unk166_3 : 2;
    u16 whiteDiffuse : 1;
    u16 unk166_6 : 2;
    u16 lightMask : 4;
    u16 unk166_12 : 4;
} ScriptModel;

extern int func_020227e0(ScriptModel *model);

int func_02022d8c(ScriptModel *model, const ScriptMeshData *mesh) {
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
    model->visible = 1;
    model->isMesh = 1;
    model->active = 1;
    model->whiteDiffuse = 0;
    model->lightMask = 15;
    for (i = 0; i < 6; i++) {
        model->motions[i].slot = -1;
        model->motions[i].active = 0;
    }
    func_020227e0(model);
    return 1;
}
