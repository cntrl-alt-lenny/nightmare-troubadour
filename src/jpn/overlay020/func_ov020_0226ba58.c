#include "../game/ov020_status.h"
#include "../game/shared_scene.h"

extern void func_ov020_0226bcbc(void *unused, int kind, int number);

static inline int IsModeOne(void) {
    return gSharedState.duelType == 1 ? 1u : 0u;
}

void func_ov020_0226ba58(Ov020DuelStatus *self) {
    if (self->enabled == 0) {
        return;
    }
    if ((IsModeOne() && gSharedState.duelResult != 0) || gSharedState.duelType == 3) {
        self->resultBanner = 1;
        func_ov020_0226bcbc(self, gSharedState.duelResult, 0);
    }
}
