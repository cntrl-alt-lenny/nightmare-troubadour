#include "../game/script_objects.h"
typedef unsigned short u16;

extern int func_02022b64(ScriptModel *model);
extern int func_020220c4(ScriptModel *model);

int func_02023b00(ScriptModel *model) {
    if (model->state.pc == 0) {
        return 0;
    }
    if (model->isMesh) {
        func_02022b64(model);
    } else {
        func_020220c4(model);
    }
    model->state.pc = 0;
    return 1;
}
