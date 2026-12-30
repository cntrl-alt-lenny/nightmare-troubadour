#include "../game/script_objects.h"
#include <nitro/io.h>
typedef unsigned short u16;
typedef unsigned int u32;

extern int func_020226c0(ScriptModel *model);
extern int func_02021e64(ScriptModel *model);

int func_02022d58(ScriptModel *model) {
    if (model->active) {
        REG_MTX_MODE = 2;
        if (!model->unscaled) {
            model->pos.x = (u32)model->pos.x << 4;
            model->pos.y = (u32)model->pos.y << 4;
            model->pos.z = (u32)model->pos.z << 4;
            model->shake.x = (u32)model->shake.x << 4;
            model->shake.y = (u32)model->shake.y << 4;
            model->shake.z = (u32)model->shake.z << 4;
            model->scale.x = (u32)model->scale.x << 4;
            model->scale.y = (u32)model->scale.y << 4;
            model->scale.z = (u32)model->scale.z << 4;
        }
        if (model->isMesh) {
            if (model->visible && model->alpha.x != 0) {
                if (!model->unk166_6 || !model->loading) {
                    func_020226c0(model);
                }
            }
        } else {
            func_02021e64(model);
        }
        if (!model->unscaled) {
            model->pos.x >>= 4;
            model->pos.y >>= 4;
            model->pos.z >>= 4;
            model->shake.x >>= 4;
            model->shake.y >>= 4;
            model->shake.z >>= 4;
            model->scale.x >>= 4;
            model->scale.y >>= 4;
            model->scale.z >>= 4;
        }
    }
    return 1;
}
