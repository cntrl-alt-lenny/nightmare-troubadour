#include "../game/ov000_object.h"
#include "../game/ov000_shared.h"

extern char data_ov011_022924fc[];
extern void func_ov011_0227ef98(int row, int column, int *x, int *y, int *width, int *height);
extern int func_ov011_02274104(Ov000Object *obj, int, int, int);
/* Its definition names only the first parameter; r1 and r2 are set for it here. */
extern void func_ov000_021b94a8(Ov000Object *obj, int x, int y);

void func_ov011_0227c778(void) {
    Ov000Object *obj = (Ov000Object *)data_ov011_022924fc;
    int x;
    int y;
    int width;
    int height;

    func_ov011_0227ef98(1, 0, &x, &y, &width, &height);
    func_ov011_02274104(obj, 0, 0x24, 0);
    x--;
    func_ov000_021b94a8(obj, x << 12, y << 12);
    func_ov000_021b9508(obj, 1);
    func_ov000_021b942c(obj, 5);
}
