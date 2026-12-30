#include "game/memory_clear.h"

typedef struct G3dModel G3dModel;
typedef struct AnmObj AnmObj;
typedef struct G3dRenderObj {
    unsigned int unk0;
    G3dModel *model;
    AnmObj *unk8;
    void *matAnmFunc;
    AnmObj *unk10;
    void *jntAnmFunc;
    AnmObj *unk18;
    void *visAnmFunc;
    char pad20[0x34];
} G3dRenderObj;

extern void *data_02093784;
extern void *data_02093780;
extern void *data_0209377c;

void func_020373f4(G3dRenderObj *object, G3dModel *model) {
    MI_CpuClear32(object, sizeof(*object));
    object->matAnmFunc = data_02093784;
    object->jntAnmFunc = data_02093780;
    object->visAnmFunc = data_0209377c;
    object->model = model;
}
