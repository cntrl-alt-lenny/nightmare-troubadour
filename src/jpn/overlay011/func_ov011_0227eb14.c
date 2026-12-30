#include "../game/ov011_shared.h"

extern void func_ov011_0227ef98(int row, int column, int *x, int *y, int *width, int *height);
extern void func_ov011_0227f10c(Ov011_0226a278 *self, int x, int y, int width, int height, int);

void func_ov011_0227eb14(Ov011_0226a278 *self) {
    int x;
    int y;
    int width;
    int height;

    func_ov011_0227ef98(self->unk370_1, self->unk370_5, &x, &y, &width, &height);
    switch (self->unk370_5) {
    case 0:
        break;
    case 1:
        x += self->unk370_9 % 2 * 25;
        y += self->unk370_9 / 2 * 24;
        break;
    case 2:
        if (self->unk370_9 < 2) {
            x += self->unk370_9 * 25;
        } else {
            x += (1 - (self->unk370_9 - 2) % 5) * -25;
            y += ((self->unk370_9 - 2) / 5 + 1) * 24;
        }
        break;
    case 3:
    case 4:
        y += self->unk370_9 * 24;
        break;
    }
    func_ov011_0227f10c(self, x, y, width, height, 0);
    self->unk374 = x;
    self->unk378 = y;
    self->unk37c = width;
    self->unk380 = height;
}
