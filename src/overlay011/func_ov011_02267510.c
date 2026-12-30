#include "game/ov011_shared.h"

extern Ov000Object data_ov011_0227d608;
extern void func_ov011_0226a324(int row, int column, int *x, int *y, int *width, int *height);
extern int func_ov011_0225f2c4(Ov000Object *model, int arg1, int index, int arg3);
extern void func_ov000_021bb654(Ov000Object *self, int x, int y);
extern void func_ov000_021bb6b4(Ov000Object *obj, int value);
extern void func_ov000_021bb5d8(Ov000Object *obj, int z);
extern void func_ov000_021bb68c(Ov000Object *self, u32 value);
extern u32 func_ov000_021bda0c(void);
extern void func_ov011_0226907c(Ov000Object *model, int index);

void func_ov011_02267510(void) {
    Ov011_0227b6c8 *ptr;
    void *obj = &data_ov011_0227d608;
    u32 column = data_ov011_0227c6c8.unkd74_5;
    int x, y, width, height;

    ptr = &data_ov011_0227b6c8;
    func_ov011_0226a324(2, column, &x, &y, &width, &height);
    func_ov011_0226907c(obj, column);
    func_ov000_021bb654(obj, (x - 1 + (column == 2 ? -24 : 0)) << 12, (y - 2) << 12);
    func_ov000_021bb6b4(obj, 1);
    func_ov000_021bb5d8(obj, 3);
    func_ov000_021bb68c(obj, 1);

    obj = &ptr->unk1d88[3];
    switch (column - 1) {
    case 0:
    case 1:
        if (func_ov000_021bda0c()) {
            func_ov011_0225f2c4(obj, 0, column + 0x20, 0);
            func_ov000_021bb654(obj, (x + 25) << 12, (y - 1) << 12);
            func_ov000_021bb6b4(obj, 1);
            func_ov000_021bb5d8(obj, 3);
            func_ov000_021bb68c(obj, 1);
        } else {
            func_ov000_021bb68c(obj, 0);
            func_ov000_021bb6b4(obj, 0);
        }
        return;
    default:
        func_ov000_021bb68c(obj, 0);
        func_ov000_021bb6b4(obj, 0);
        return;
    }
}
