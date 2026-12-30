#include "../game/ov011_shared.h"
#include "../game/ov000_shared.h"

extern Ov000Object data_ov011_02292268;
extern void func_ov011_0227ef98(int row, int column, int *x, int *y, int *width, int *height);
extern int func_ov011_02274104(Ov000Object *model, int arg1, int index, int arg3);
extern void func_ov000_021b94a8(Ov000Object *self, int x, int y);
extern void func_ov000_021b94e0(Ov000Object *self, u32 value);
extern u32 func_ov000_021bb864(void);
extern void func_ov011_0227dcf0(Ov000Object *model, int index);

void func_ov011_0227c320(void) {
    Ov011_0227b6c8 *ptr;
    void *obj = &data_ov011_02292268;
    u32 column = data_ov011_02291328.unkd74_5;
    int x, y, width, height;

    ptr = &data_ov011_02290328;
    func_ov011_0227ef98(2, column, &x, &y, &width, &height);
    func_ov011_0227dcf0(obj, column);
    func_ov000_021b94a8(obj, (x - 1 + (column == 2 ? -24 : 0)) << 12, (y - 2) << 12);
    func_ov000_021b9508(obj, 1);
    func_ov000_021b942c(obj, 3);
    func_ov000_021b94e0(obj, 1);

    obj = &ptr->unk1d88[3];
    switch (column - 1) {
    case 0:
    case 1:
        if (func_ov000_021bb864()) {
            func_ov011_02274104(obj, 0, column + 0x20, 0);
            func_ov000_021b94a8(obj, (x + 25) << 12, (y - 1) << 12);
            func_ov000_021b9508(obj, 1);
            func_ov000_021b942c(obj, 3);
            func_ov000_021b94e0(obj, 1);
        } else {
            func_ov000_021b94e0(obj, 0);
            func_ov000_021b9508(obj, 0);
        }
        return;
    default:
        func_ov000_021b94e0(obj, 0);
        func_ov000_021b9508(obj, 0);
        return;
    }
}
