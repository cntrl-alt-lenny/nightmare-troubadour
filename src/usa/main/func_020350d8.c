#include "game/types.h"
#include "../game/library_objects.h"

extern void func_02035174(u32 *bits, G3dAnmObj *obj);
extern void func_020351ec(G3dAnmObj **list, G3dAnmObj *obj);

void func_020350d8(G3dRenderObj *render, G3dAnmObj *obj) {
    switch (obj->data->header[0]) {
    case 'M':
        func_02035174(render->matHints, obj);
        func_020351ec(&render->matAnm, obj);
        return;
    case 'J':
        func_02035174(render->jntHints, obj);
        func_020351ec(&render->jntAnm, obj);
        return;
    case 'V':
        func_02035174(render->visHints, obj);
        func_020351ec(&render->visAnm, obj);
        return;
    }
}
