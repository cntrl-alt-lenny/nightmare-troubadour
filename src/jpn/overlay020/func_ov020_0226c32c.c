#include "../game/ov020_status.h"

extern void func_ov020_0226c1cc(Ov020DuelStatus *status, int visible);

void func_ov020_0226c32c(Ov020DuelStatus *status, int enabled) {
    status->enabled = enabled;
    if (!enabled) {
        return;
    }
    func_ov020_0226c1cc(status, status->visible);
}
