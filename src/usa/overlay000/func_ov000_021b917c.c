#include "../game/angle_tables.h"
#include "../game/ov000_object.h"

extern u32 func_ov000_021b95f8(Ov000Object *obj);
extern void func_ov000_021b82d8(Ov000Object *obj, int x, int y);
extern int func_ov000_021b9644(void);
extern u32 func_ov000_021b9614(Ov000Object *obj);
extern int func_ov000_021b9388(Ov000Object *obj);
extern int func_ov000_021b811c(Ov000Object *obj);

static inline int FixedMul(int a, int b) {
    return (int)(((long long)a * b + 0x800) >> 12);
}

int func_ov000_021b917c(Ov000Object *obj) {
    if (func_ov000_021b95f8(obj)) {
        if (obj->unkD1 != 0) {
            int time = obj->unkD1 - obj->unkD0;
            int scale;

            if (time < 0) {
                time = 0;
            }
            scale = gSinCosTable[(((0xff - time) * 64) >> 4) * 2];
            func_ov000_021b82d8(obj, obj->unkC4 + FixedMul(obj->unkBC, scale),
                                obj->unkC8 + FixedMul(obj->unkC0, scale));
            obj->unkD1 = time;
        }
        if (!func_ov000_021b9644() && func_ov000_021b9614(obj) && !obj->unkD2_0) {
            func_ov000_021b9388(obj);
        }
    }
    func_ov000_021b811c(obj);
    return 0;
}
