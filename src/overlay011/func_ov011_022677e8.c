#include "game/ov011_shared.h"

extern void func_ov011_0226a324(int row, int column, int *x, int *y, int *width, int *height);
extern int func_ov011_0225f2c4(Ov000Object *model, int arg1, int index, int arg3);
extern void func_ov000_021bb654(Ov000Object *self, int x, int y);
extern void func_ov000_021bb6b4(Ov000Object *obj, int value);
extern void func_ov000_021bb5d8(Ov000Object *obj, int z);
extern void func_ov011_02269128(Ov000Object *model, unsigned int index, int arg2);

void func_ov011_022677e8(int row, int column) {
    Ov011_0227b6c8 *ptr = &data_ov011_0227b6c8;
    enum { ROW_ONE, OTHER_ROWS } index = row == 1 ? ROW_ONE : OTHER_ROWS;
    Ov000Object *obj = &ptr->unk1d88[index];
    int x, y, width, height;

    func_ov011_0226a324(row, column, &x, &y, &width, &height);
    if (row == 1 && column == 0) {
        obj = &ptr->unk20f8;
        func_ov011_0225f2c4(obj, 0, 0x23, 0);
        x--;
    } else {
        func_ov000_021bb6b4(&ptr->unk20f8, 0);
        func_ov011_02269128(obj, row, column);
        if (row == 1) {
            if (column == 7 || column == 8) {
                x -= 4;
                y -= 6;
            } else {
                x -= 4;
                y -= 5;
            }
        } else if (row == 0) {
            x++;
            y++;
        } else if (row == 2 && column == 0) {
            y++;
        }
    }
    func_ov000_021bb654(obj, x << 12, y << 12);
    func_ov000_021bb6b4(obj, 1);
    func_ov000_021bb5d8(obj, 5);
}
