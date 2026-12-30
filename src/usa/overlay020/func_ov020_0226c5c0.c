#include "../game/ov020_status.h"

extern void func_ov020_0226c460(Ov020DuelStatus *status, int visible);

void func_ov020_0226c5c0(Ov020DuelStatus *status, int enabled) {
    status->enabled = enabled;
    if (!enabled) {
        return;
    }
    func_ov020_0226c460(status, status->visible);
}
