#include "../game/ov020_status.h"

extern void func_ov020_0226af0c(Ov020DuelStatus *self, int player);
extern void func_ov020_0226acbc(Ov020DuelStatus *self, int player);
extern void func_ov020_02269ddc(Ov020DuelStatus *self);
extern void func_ov020_0226a7f4(Ov020DuelStatus *self);
extern void func_ov020_0226b334(Ov020DuelStatus *self, int player);
extern void func_ov020_0226a16c(Ov020DuelStatus *self);

void func_ov020_02269d40(Ov020DuelStatus *self) {
    int i;

    if (self->enabled == 0) {
        return;
    }
    for (i = 0; i < 2; i++) {
        func_ov020_0226af0c(self, i);
        func_ov020_0226acbc(self, i);
    }
    func_ov020_02269ddc(self);
    if (self->slide == 0) {
        return;
    }
    func_ov020_0226a7f4(self);
    for (i = 0; i < 2; i++) {
        func_ov020_0226b334(self, i);
    }
    func_ov020_0226a16c(self);
}
