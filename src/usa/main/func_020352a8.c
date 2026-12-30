#include "../game/library_objects.h"
#include <nitro/mi.h>

extern G3dBlendMat *data_02091ec4;
extern G3dBlendJnt *data_02091ec0;
extern G3dBlendVis *data_02091ebc;

void func_020352a8(G3dRenderObj *object, G3dModel *model) {
    MI_CpuClear32(object, sizeof(*object));
    object->matAnmFunc = data_02091ec4;
    object->jntAnmFunc = data_02091ec0;
    object->visAnmFunc = data_02091ebc;
    object->model = model;
}
