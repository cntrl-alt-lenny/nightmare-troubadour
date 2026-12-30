#include "../game/ov000_object.h"
#include "../game/ov011_shared.h"

extern void func_ov011_02281178(int row, int column, int *x, int *y, int *width, int *height);
extern void func_ov011_022812ec(Ov011_0226a278 *self, int x, int y, int width, int height, int);

void func_ov011_022810cc(Ov011_0226a278 *self) {
    int x;
    int y;
    int width;
    int height;
    u32 row = self->unk370_1;
    u32 column = self->unk370_5;

    func_ov011_02281178(row, column, &x, &y, &width, &height);
    if (row == 1 && column != 0) {
        y -= 3;
    }
    func_ov011_022812ec(self, x, y, width, height, 0);
    self->unk374 = x;
    self->unk378 = y;
    self->unk37c = width;
    self->unk380 = height;
}
