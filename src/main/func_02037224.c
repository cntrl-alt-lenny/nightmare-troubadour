#include "game/types.h"
#include "game/library_objects.h"

extern void func_020372c0(u32 *bits, G3dAnmObj *obj);
extern void func_02037338(G3dAnmObj **list, G3dAnmObj *obj);

void func_02037224(G3dRenderObj *render, G3dAnmObj *obj) {
    switch (obj->data->header[0]) {
    case 'M':
        func_020372c0(render->matHints, obj);
        func_02037338(&render->matAnm, obj);
        return;
    case 'J':
        func_020372c0(render->jntHints, obj);
        func_02037338(&render->jntAnm, obj);
        return;
    case 'V':
        func_020372c0(render->visHints, obj);
        func_02037338(&render->visAnm, obj);
        return;
    }
}
