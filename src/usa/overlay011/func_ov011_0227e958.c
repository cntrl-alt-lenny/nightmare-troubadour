#include "../game/ov000_object.h"
#include "../game/ov000_shared.h"

extern char data_ov011_022946dc[];
extern void func_ov011_02281178(int row, int column, int *x, int *y, int *width, int *height);
extern int func_ov011_022762e4(Ov000Object *obj, int, int, int);
/* Its definition names only the first parameter; r1 and r2 are set for it here. */
extern void func_ov000_021b95a8(Ov000Object *obj, int x, int y);

void func_ov011_0227e958(void) {
    Ov000Object *obj = (Ov000Object *)data_ov011_022946dc;
    int x;
    int y;
    int width;
    int height;

    func_ov011_02281178(1, 0, &x, &y, &width, &height);
    func_ov011_022762e4(obj, 0, 0x24, 0);
    x--;
    func_ov000_021b95a8(obj, x << 12, y << 12);
    func_ov000_021b9608(obj, 1);
    func_ov000_021b952c(obj, 5);
}
