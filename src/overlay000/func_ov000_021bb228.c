#include "game/ov000_object.h"

extern short gSinCosTable[];

extern u32 func_ov000_021bb6a4(Ov000Object *obj);
extern void func_ov000_021ba384(Ov000Object *obj, int x, int y);
extern int func_ov000_021bb6f0(void);
/* Its definition is written as void (void), but the result is tested here. */
extern int func_ov000_021bb6c0(Ov000Object *obj);
extern int func_ov000_021bb434(Ov000Object *obj);
extern int func_ov000_021ba1c8(Ov000Object *obj);

static inline int FixedMul(int a, int b) {
    return (int)(((long long)a * b + 0x800) >> 12);
}

int func_ov000_021bb228(Ov000Object *obj) {
    if (func_ov000_021bb6a4(obj)) {
        if (obj->unkD1 != 0) {
            int time = obj->unkD1 - obj->unkD0;
            int scale;

            if (time < 0) {
                time = 0;
            }
            scale = gSinCosTable[(((0xff - time) * 64) >> 4) * 2];
            func_ov000_021ba384(obj, obj->unkC4 + FixedMul(obj->unkBC, scale),
                                obj->unkC8 + FixedMul(obj->unkC0, scale));
            obj->unkD1 = time;
        }
        if (!func_ov000_021bb6f0() && func_ov000_021bb6c0(obj) && !obj->unkD2_0) {
            func_ov000_021bb434(obj);
        }
    }
    func_ov000_021ba1c8(obj);
    return 0;
}
