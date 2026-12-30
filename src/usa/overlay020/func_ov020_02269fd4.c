#include "../game/ov020_status.h"

extern void func_ov020_0226b1a0(Ov020DuelStatus *self, int player);
extern void func_ov020_0226af50(Ov020DuelStatus *self, int player);
extern void func_ov020_0226a070(Ov020DuelStatus *self);
extern void func_ov020_0226aa88(Ov020DuelStatus *self);
extern void func_ov020_0226b5c8(Ov020DuelStatus *self, int player);
extern void func_ov020_0226a400(Ov020DuelStatus *self);

void func_ov020_02269fd4(Ov020DuelStatus *self) {
    int i;

    if (self->enabled == 0) {
        return;
    }
    for (i = 0; i < 2; i++) {
        func_ov020_0226b1a0(self, i);
        func_ov020_0226af50(self, i);
    }
    func_ov020_0226a070(self);
    if (self->slide == 0) {
        return;
    }
    func_ov020_0226aa88(self);
    for (i = 0; i < 2; i++) {
        func_ov020_0226b5c8(self, i);
    }
    func_ov020_0226a400(self);
}
