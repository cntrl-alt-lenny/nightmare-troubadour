#include "../game/ov000_object.h"
#include "../game/ov000_shared.h"

extern int func_ov011_022762e4(Ov000Object *obj, int, int, int);
/* Its definition names only the first parameter; r1 and r2 are set for it here. */
extern void func_ov000_021b95a8(Ov000Object *obj, int x, int y);

void func_ov011_0227ad44(Ov000Object *objs, int arg1, int value, int x, unsigned int y, int width, int count, int fill) {
    int i = 0;
    int j;

    x += (width * (count - 1)) << 12;
    if (value != 0) {
        while ((value | fill) != 0 && count-- != 0) {
            int digit = value % 10;

            value /= 10;
            func_ov011_022762e4(&objs[i], 0, arg1, digit);
            func_ov000_021b95a8(&objs[i], x, y);
            func_ov000_021b9608(&objs[i], 1);
            x -= width << 12;
            i++;
        }
    } else {
        while (count-- != 0) {
            func_ov011_022762e4(&objs[i], 0, arg1, 0);
            func_ov000_021b95a8(&objs[i], x, y);
            func_ov000_021b9608(&objs[i], 1);
            x -= width << 12;
            i++;
            if (fill == 0) {
                break;
            }
        }
    }
    for (j = 0; j < count; j++) {
        func_ov011_022762e4(&objs[i], 0, arg1, 0);
        func_ov000_021b9608(&objs[i++], 0);
    }
}
