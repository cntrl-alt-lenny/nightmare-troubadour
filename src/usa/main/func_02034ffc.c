#include "game/types.h"
#include "../game/library_objects.h"

extern int func_02035064(G3dAnmObj **list, G3dAnmObj *node);

void func_02034ffc(G3dRenderObj *obj, G3dAnmObj *arg) {
    if (func_02035064(&obj->matAnm, arg) != 0 || func_02035064(&obj->jntAnm, arg) != 0 ||
        func_02035064(&obj->visAnm, arg) != 0) {
        obj->flags |= G3D_OBJ_HINTS_OLD;
    }
}
