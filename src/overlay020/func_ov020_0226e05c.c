#include "game/shared_scene.h"

typedef struct Ov020StatusPanel {
    int unk0;
    char pad4[0x5c];
    int unk60;
} Ov020StatusPanel;

extern void func_ov020_0226e2c0(void *unused, int kind, int number);

static inline int IsModeOne(void) {
    return gSharedState.duelType == 1 ? 1u : 0u;
}

void func_ov020_0226e05c(Ov020StatusPanel *self) {
    if (self->unk0 == 0) {
        return;
    }
    if ((IsModeOne() && gSharedState.duelResult != 0) || gSharedState.duelType == 3) {
        self->unk60 = 1;
        func_ov020_0226e2c0(self, gSharedState.duelResult, 0);
    }
}
