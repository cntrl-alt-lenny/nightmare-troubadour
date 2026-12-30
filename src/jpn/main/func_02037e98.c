#include <nitro/mi.h>
#include "../game/model_commands.h"
#include "../game/library_objects.h"

typedef unsigned int u32;
typedef G3dAnmObj AnmObj;
extern void func_02037f94(u32 *bits, AnmObj *obj);
extern void func_0203800c(G3dRenderState *state, G3dRenderObj *obj);

void func_02037e98(G3dRenderObj *obj) {
    G3dRenderState state;

    if ((obj->flags & G3D_OBJ_HINTS_OLD) == G3D_OBJ_HINTS_OLD) {
        MI_CpuClear32(obj->matHints, sizeof(obj->matHints));
        MI_CpuClear32(obj->jntHints, sizeof(obj->jntHints));
        MI_CpuClear32(obj->visHints, sizeof(obj->visHints));
        if (obj->matAnm != 0) {
            func_02037f94(obj->matHints, obj->matAnm);
        }
        if (obj->jntAnm != 0) {
            func_02037f94(obj->jntHints, obj->jntAnm);
        }
        if (obj->visAnm != 0) {
            func_02037f94(obj->visHints, obj->visAnm);
        }
        obj->flags &= ~G3D_OBJ_HINTS_OLD;
    }
    if (gG3dRenderState != 0) {
        func_0203800c(gG3dRenderState, obj);
        return;
    }
    gG3dRenderState = &state;
    func_0203800c(&state, obj);
    gG3dRenderState = 0;
}
