typedef unsigned int u32;

typedef struct {
    char pad0[0xd0];
    u32 unkD0_0 : 19;
    u32 unkD0_19 : 1;
    u32 unkD0_20 : 12;
} Object;

/* Defined with (void), but called with three arguments, which they leave in place for the function they call. */
extern void func_ov000_021bb5b4(void *obj, int *x, int *y);
extern void func_ov000_021bb648(void *obj, int *x, int *y);
extern u32 Touch_IsHeld(void);
extern int func_02006590(void);
extern void Touch_GetPoint(int *x, int *y);
extern u32 Touch_IsPressed(void);
extern Object *func_ov000_021bb730(void);
extern void func_ov000_021bb720(Object *obj);
extern int func_ov000_021bb5cc(Object *obj);

int func_ov000_021bb434(Object *obj) {
    int x, y;
    int width, height;
    int touchX, touchY;

    func_ov000_021bb5b4(obj, &width, &height);
    func_ov000_021bb648(obj, &x, &y);
    obj->unkD0_19 = 0;
    if (Touch_IsHeld() || func_02006590()) {
        Touch_GetPoint(&touchX, &touchY);
        touchX <<= 12;
        touchY <<= 12;
        width += 0x2000;
        height += 0x2000;
        x -= width >> 1;
        y -= height >> 1;
        if (touchX >= x && touchX < x + width && touchY >= y && touchY < y + height) {
            obj->unkD0_19 = 1;
        }
    }
    if (Touch_IsPressed() && obj->unkD0_19) {
        if (func_ov000_021bb730() == 0) {
            func_ov000_021bb720(obj);
        } else {
            int priority = func_ov000_021bb5cc(obj);

            if (priority <= func_ov000_021bb5cc(func_ov000_021bb730())) {
                func_ov000_021bb720(obj);
            }
        }
    }
    return 0;
}
