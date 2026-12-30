#include "game/ov000_object.h"

typedef struct {
    char pad0[0x32];
    unsigned short unk32;
} Unk021b9034;

extern int func_ov000_021b91b4(Ov000Texture *arg0);
extern void func_02036c2c(void *obj);
extern int func_02036c94(void *obj, void *arg1, int arg2, int arg3);
extern void func_02036a10(void *obj);
extern int func_02036a68(void *obj, void *arg1, int arg2, int arg3);

int func_ov000_021b9034(void *obj, Unk021b9034 **arg1, int arg2, int arg3) {
    Unk021b9034 *unk = *arg1;
    int result = 0;

    func_ov000_021b91b4((Ov000Texture *)arg1);
    if (obj != 0) {
        func_02036c2c(obj);
        result = func_02036c94(obj, unk, arg2, arg3);
        if (unk->unk32 & 1) {
            func_02036a10(obj);
            result = func_02036a68(obj, unk, arg2, arg3);
        }
    }
    return result;
}
