#include "../game/script_objects.h"
typedef unsigned short u16;

extern int func_02022b1c(ScriptModel *model);
extern int func_0202207c(ScriptModel *model);

int func_02023ab8(ScriptModel *model) {
    if (model->state.pc == 0) {
        return 0;
    }
    if (model->isMesh) {
        func_02022b1c(model);
    } else {
        func_0202207c(model);
    }
    model->state.pc = 0;
    return 1;
}
