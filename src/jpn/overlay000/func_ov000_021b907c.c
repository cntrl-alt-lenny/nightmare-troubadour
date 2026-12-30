#include "../game/angle_tables.h"
#include "../game/ov000_object.h"

extern u32 func_ov000_021b94f8(Ov000Object *obj);
extern void func_ov000_021b81d8(Ov000Object *obj, int x, int y);
extern int func_ov000_021b9544(void);
extern u32 func_ov000_021b9514(Ov000Object *obj);
extern int func_ov000_021b9288(Ov000Object *obj);
extern int func_ov000_021b801c(Ov000Object *obj);

static inline int FixedMul(int a, int b) {
    return (int)(((long long)a * b + 0x800) >> 12);
}

int func_ov000_021b907c(Ov000Object *obj) {
    if (func_ov000_021b94f8(obj)) {
        if (obj->unkD1 != 0) {
            int time = obj->unkD1 - obj->unkD0;
            int scale;

            if (time < 0) {
                time = 0;
            }
            scale = gSinCosTable[(((0xff - time) * 64) >> 4) * 2];
            func_ov000_021b81d8(obj, obj->unkC4 + FixedMul(obj->unkBC, scale),
                                obj->unkC8 + FixedMul(obj->unkC0, scale));
            obj->unkD1 = time;
        }
        if (!func_ov000_021b9544() && func_ov000_021b9514(obj) && !obj->unkD2_0) {
            func_ov000_021b9288(obj);
        }
    }
    func_ov000_021b801c(obj);
    return 0;
}
