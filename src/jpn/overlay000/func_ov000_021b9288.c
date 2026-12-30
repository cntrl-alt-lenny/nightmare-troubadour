#include "../game/ov000_object.h"

extern void func_ov000_021b9408(Ov000Object *obj, int *x, int *y);
extern void func_ov000_021b949c(Ov000Object *obj, int *x, int *y);
extern u32 Touch_IsHeld(void);
extern u32 func_02006488(void);
extern void Touch_GetPoint(int *x, int *y);
extern u32 Touch_IsPressed(void);
extern Ov000Object *func_ov000_021b9584(void);
extern void func_ov000_021b9574(Ov000Object *obj);
extern int func_ov000_021b9420(Ov000Object *obj);

int func_ov000_021b9288(Ov000Object *obj) {
    int x, y;
    int width, height;
    int touchX, touchY;

    func_ov000_021b9408(obj, &width, &height);
    func_ov000_021b949c(obj, &x, &y);
    obj->unkD2_3 = 0;
    if (Touch_IsHeld() || func_02006488()) {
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
        if (func_ov000_021b9584() == 0) {
            func_ov000_021b9574(obj);
        } else {
            int priority = func_ov000_021b9420(obj);

            if (priority <= func_ov000_021b9420(func_ov000_021b9584())) {
                func_ov000_021b9574(obj);
            }
        }
    }
    return 0;
}
