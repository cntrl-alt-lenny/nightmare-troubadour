#include "game/types.h"
#include "../game/library_objects.h"

extern void func_02035134(u32 *bits, G3dAnmObj *obj);
extern void func_020351ac(G3dAnmObj **list, G3dAnmObj *obj);

void func_02035098(G3dRenderObj *render, G3dAnmObj *obj) {
    switch (obj->data->header[0]) {
    case 'M':
        func_02035134(render->matHints, obj);
        func_020351ac(&render->matAnm, obj);
        return;
    case 'J':
        func_02035134(render->jntHints, obj);
        func_020351ac(&render->jntAnm, obj);
        return;
    case 'V':
        func_02035134(render->visHints, obj);
        func_020351ac(&render->visAnm, obj);
        return;
    }
}
