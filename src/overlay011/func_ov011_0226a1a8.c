#include "game/ov000_object.h"
#include "game/ov011_shared.h"

extern void func_ov011_0226a324(int row, int column, int *x, int *y, int *width, int *height);
extern void func_ov011_0226a498(Ov011_0226a278 *self, int x, int y, int width, int height, int);
extern void func_ov011_0226a278(Ov011_0226a278 *self);
extern void func_ov000_021bb6b4(Ov000Object *obj, unsigned int value);

void func_ov011_0226a1a8(Ov011_0226a278 *self) {
    u32 i;
    int x;
    int y;
    int width;
    int height;

    self->unk370_21 = 15;
    func_ov011_0226a324(6, 0, &x, &y, &width, &height);
    func_ov011_0226a498(self, x, y, width, height, 1);
    func_ov011_0226a278(self);
    for (i = 0; i < 4; i++) {
        func_ov000_021bb6b4(&self->unk0[i], 0);
    }
}
