#include "game/ov020_status.h"

extern void func_ov020_0226d510(Ov020StatusPanel *self, int player);
extern void func_ov020_0226d2c0(Ov020StatusPanel *self, int player);
extern void func_ov020_0226c3dc(Ov020StatusPanel *self);
extern void func_ov020_0226cdf4(Ov020StatusPanel *self);
extern void func_ov020_0226d938(Ov020StatusPanel *self, int player);
extern void func_ov020_0226c76c(Ov020StatusPanel *self);

void func_ov020_0226c340(Ov020StatusPanel *self) {
    int i;

    if (self->enabled == 0) {
        return;
    }
    for (i = 0; i < 2; i++) {
        func_ov020_0226d510(self, i);
        func_ov020_0226d2c0(self, i);
    }
    func_ov020_0226c3dc(self);
    if (self->slide == 0) {
        return;
    }
    func_ov020_0226cdf4(self);
    for (i = 0; i < 2; i++) {
        func_ov020_0226d938(self, i);
    }
    func_ov020_0226c76c(self);
}
