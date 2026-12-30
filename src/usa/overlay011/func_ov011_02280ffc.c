#include "../game/ov000_object.h"
#include "../game/ov011_shared.h"
#include "../game/ov000_shared.h"

extern void func_ov011_02281178(int row, int column, int *x, int *y, int *width, int *height);
extern void func_ov011_022812ec(Ov011_0226a278 *self, int x, int y, int width, int height, int);
extern void func_ov011_022810cc(Ov011_0226a278 *self);

void func_ov011_02280ffc(Ov011_0226a278 *self) {
    u32 i;
    int x;
    int y;
    int width;
    int height;

    self->unk370_21 = 15;
    func_ov011_02281178(6, 0, &x, &y, &width, &height);
    func_ov011_022812ec(self, x, y, width, height, 1);
    func_ov011_022810cc(self);
    for (i = 0; i < 4; i++) {
        func_ov000_021b9608(&self->unk0[i], 0);
    }
}
