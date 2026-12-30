#include "game/script_objects.h"
typedef unsigned short u16;

extern int func_02022d0c(ScriptModel *model);
extern int func_0202226c(ScriptModel *model);

int func_02023ca8(ScriptModel *model) {
    if (model->state.pc == 0) {
        return 0;
    }
    if (model->isMesh) {
        func_02022d0c(model);
    } else {
        func_0202226c(model);
    }
    model->state.pc = 0;
    return 1;
}
