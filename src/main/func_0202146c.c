#include "game/memory_clear.h"
#include "game/script_objects.h"

typedef struct {
    const void *unk0;
    char pad4[0xcc];
} ScriptCameraView;

extern char data_0219093c[0xd0];
extern int func_02020b2c(ScriptCamera *camera);

ScriptCameraView *func_0202146c(const void *commands) {
    ScriptCameraView *cameras = (ScriptCameraView *)data_0219093c;
    int i;

    for (i = 0; i < 1; i++) {
        if (cameras[i].unk0 == 0) {
            break;
        }
    }
    if (i == 1) {
        return 0;
    }
    MI_CpuClear32(&cameras[i], sizeof(ScriptCameraView));
    cameras[i].unk0 = commands;
    func_02020b2c((ScriptCamera *)&cameras[i]);
    return &cameras[i];
}
