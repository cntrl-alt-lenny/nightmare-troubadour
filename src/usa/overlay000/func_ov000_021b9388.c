#include "../game/ov000_object.h"

extern void func_ov000_021b9508(Ov000Object *obj, int *x, int *y);
extern void func_ov000_021b959c(Ov000Object *obj, int *x, int *y);
extern u32 Touch_IsHeld(void);
extern u32 func_020064b8(void);
extern void Touch_GetPoint(int *x, int *y);
extern u32 Touch_IsPressed(void);
extern Ov000Object *func_ov000_021b9684(void);
extern void func_ov000_021b9674(Ov000Object *obj);
extern int func_ov000_021b9520(Ov000Object *obj);

int func_ov000_021b9388(Ov000Object *obj) {
    int x, y;
    int width, height;
    int touchX, touchY;

    func_ov000_021b9508(obj, &width, &height);
    func_ov000_021b959c(obj, &x, &y);
    obj->unkD2_3 = 0;
    if (Touch_IsHeld() || func_020064b8()) {
        Touch_GetPoint(&touchX, &touchY);
        touchX <<= 12;
        touchY <<= 12;
        width += 0x2000;
        height += 0x2000;
        x -= width >> 1;
        y -= height >> 1;
        if (touchX >= x && touchX < x + width && touchY >= y && touchY < y + height) {
            obj->unkD2_3 = 1;
        }
    }
    if (Touch_IsPressed() && obj->unkD2_3) {
        if (func_ov000_021b9684() == 0) {
            func_ov000_021b9674(obj);
        } else {
            int priority = func_ov000_021b9520(obj);

            if (priority <= func_ov000_021b9520(func_ov000_021b9684())) {
                func_ov000_021b9674(obj);
            }
        }
    }
    return 0;
}
