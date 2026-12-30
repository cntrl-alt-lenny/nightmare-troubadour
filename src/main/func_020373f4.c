#include "game/library_objects.h"
#include <nitro/mi.h>

extern G3dBlendMat *data_02093784;
extern G3dBlendJnt *data_02093780;
extern G3dBlendVis *data_0209377c;

void func_020373f4(G3dRenderObj *object, G3dModel *model) {
    MI_CpuClear32(object, sizeof(*object));
    object->matAnmFunc = data_02093784;
    object->jntAnmFunc = data_02093780;
    object->visAnmFunc = data_0209377c;
    object->model = model;
}
