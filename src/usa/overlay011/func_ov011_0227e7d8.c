#include "../game/ov011_shared.h"
#include "../game/ov000_shared.h"

extern void func_ov011_02281178(int row, int column, int *x, int *y, int *width, int *height);
extern int func_ov011_022762e4(Ov000Object *model, int arg1, int index, int arg3);
extern void func_ov000_021b95a8(Ov000Object *self, int x, int y);
extern void func_ov011_0227ff7c(Ov000Object *model, unsigned int index, int arg2);

void func_ov011_0227e7d8(int row, int column) {
    Ov011_0227b6c8 *ptr = &data_ov011_02292508;
    enum { ROW_ONE, OTHER_ROWS } index = row == 1 ? ROW_ONE : OTHER_ROWS;
    Ov000Object *obj = &ptr->unk1d88[index];
    int x, y, width, height;

    func_ov011_02281178(row, column, &x, &y, &width, &height);
    if (row == 1 && column == 0) {
        obj = &ptr->unk20f8;
        func_ov011_022762e4(obj, 0, 0x23, 0);
        x--;
    } else {
        func_ov000_021b9608(&ptr->unk20f8, 0);
        func_ov011_0227ff7c(obj, row, column);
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
    func_ov000_021b95a8(obj, x << 12, y << 12);
    func_ov000_021b9608(obj, 1);
    func_ov000_021b952c(obj, 5);
}
