#include "../game/ov000_object.h"
#include "../game/ov011_shared.h"
#include "../game/ov000_shared.h"

extern void func_ov011_0227ef98(int row, int column, int *x, int *y, int *width, int *height);
extern void func_ov011_0227f10c(Ov011_0226a278 *self, int x, int y, int width, int height, int);
extern void func_ov011_0227eeec(Ov011_0226a278 *self);

void func_ov011_0227ee1c(Ov011_0226a278 *self) {
    u32 i;
    int x;
    int y;
    int width;
    int height;

    self->unk370_21 = 15;
    func_ov011_0227ef98(6, 0, &x, &y, &width, &height);
    func_ov011_0227f10c(self, x, y, width, height, 1);
    func_ov011_0227eeec(self);
    for (i = 0; i < 4; i++) {
        func_ov000_021b9508(&self->unk0[i], 0);
    }
}
