#include "game/types.h"
#include "game/library_objects.h"

extern int func_020371b0(G3dAnmObj **list, G3dAnmObj *node);

void func_02037148(G3dRenderObj *obj, G3dAnmObj *arg) {
    if (func_020371b0(&obj->matAnm, arg) != 0 || func_020371b0(&obj->jntAnm, arg) != 0 ||
        func_020371b0(&obj->visAnm, arg) != 0) {
        obj->flags |= G3D_OBJ_HINTS_OLD;
    }
}
