#include "game/model_commands.h"
#include "game/library_objects.h"
#include "game/memory_clear.h"

typedef unsigned int u32;
typedef G3dAnmObj AnmObj;
extern void func_0203a120(u32 *bits, AnmObj *obj);
extern void func_0203a198(G3dRenderState *state, G3dRenderObj *obj);

void func_0203a024(G3dRenderObj *obj) {
    G3dRenderState state;

    if ((obj->flags & G3D_OBJ_HINTS_OLD) == G3D_OBJ_HINTS_OLD) {
        MI_CpuClear32(obj->matHints, sizeof(obj->matHints));
        MI_CpuClear32(obj->jntHints, sizeof(obj->jntHints));
        MI_CpuClear32(obj->visHints, sizeof(obj->visHints));
        if (obj->matAnm != 0) {
            func_0203a120(obj->matHints, obj->matAnm);
        }
        if (obj->jntAnm != 0) {
            func_0203a120(obj->jntHints, obj->jntAnm);
        }
        if (obj->visAnm != 0) {
            func_0203a120(obj->visHints, obj->visAnm);
        }
        obj->flags &= ~G3D_OBJ_HINTS_OLD;
    }
    if (gG3dRenderState != 0) {
        func_0203a198(gG3dRenderState, obj);
        return;
    }
    gG3dRenderState = &state;
    func_0203a198(&state, obj);
    gG3dRenderState = 0;
}
