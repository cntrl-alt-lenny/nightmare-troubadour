#include "../game/library_objects.h"
#include <nitro/mi.h>

extern G3dBlendMat *data_02091e64;
extern G3dBlendJnt *data_02091e60;
extern G3dBlendVis *data_02091e5c;

void func_02035268(G3dRenderObj *object, G3dModel *model) {
    MI_CpuClear32(object, sizeof(*object));
    object->matAnmFunc = data_02091e64;
    object->jntAnmFunc = data_02091e60;
    object->visAnmFunc = data_02091e5c;
    object->model = model;
}
