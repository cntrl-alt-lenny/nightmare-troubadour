#include "../game/script_objects.h"

int func_02022d50(ScriptModel *model) {
    if (model->active) {
        if (model->isMesh) {
            return 1;
        }
        if (model->resources.object != 0) {
            return model->resources.object->uploading == 0;
        }
    }
    return 0;
}
