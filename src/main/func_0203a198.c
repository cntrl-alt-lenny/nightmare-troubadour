#include "game/model_commands.h"
#include "game/model_callbacks.h"
#include "game/memory_clear.h"

extern JointScale data_020937e4[];
extern SendJointSrt data_020937d8[];
extern SendTexMtx data_020937f0[];
extern void G3dDrawInternal_Loop_(G3dRenderState *state);

void func_0203a198(G3dRenderState *state, G3dRenderObj *obj) {
    MI_CpuClearFast(state, sizeof(G3dRenderState));
    state->unitScale[0] = 1;
    state->flags = G3D_STATE_VISIBLE;
    if (obj->sbc != 0) {
        state->pc = obj->sbc;
    } else {
        state->pc = (unsigned char *)obj->model + obj->model->sbcOffset;
    }
    state->renderObj = obj;
    state->nodeDictionary = (unsigned char *)obj->model + 0x40;
    state->materials = (unsigned char *)obj->model + obj->model->materialOffset;
    state->shapeDictionary = (unsigned char *)obj->model + obj->model->shapeOffset;
    state->jointScaleFunc = data_020937e4[obj->model->jointMode];
    state->sendJointSrtFunc = data_020937d8[obj->model->jointMode];
    state->sendTexMtx = data_020937f0[obj->model->textureMatrixMode];
    state->positionScale = obj->model->positionScale;
    state->alternatePositionScale = obj->model->alternatePositionScale;
    if (obj->callback != 0 && obj->callbackCommand < 32) {
        state->callback[obj->callbackCommand] = obj->callback;
        state->callbackTiming[obj->callbackCommand] = obj->callbackTiming;
    }
    if (obj->flags & G3D_OBJ_RECORD) {
        state->flags |= G3D_STATE_RECORD;
    }
    if (obj->flags & G3D_OBJ_NO_GE_COMMANDS) {
        state->flags |= G3D_STATE_NO_GE_COMMANDS;
    }
    if (obj->flags & 4) {
        state->flags |= G3D_STATE_SKIP_DRAWING;
    }
    if (obj->flags & 8) {
        state->flags |= 0x400;
    }
    if (obj->initCallback != 0) {
        obj->initCallback(state);
    }
    G3dDrawInternal_Loop_(state);
    obj->flags &= ~G3D_OBJ_RECORD;
}
