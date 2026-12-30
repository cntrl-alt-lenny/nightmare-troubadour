#include "game/memory_clear.h"

typedef struct Ov000Texture Ov000Texture;
typedef struct {
    char pad0[0xd0];
    unsigned unkD0_0 : 8;
    unsigned unkD0_8 : 8;
    unsigned unkD0_16 : 2;
    unsigned unkD0_18 : 1;
    char padD4[8];
} Ov000Object;
typedef Ov000Object Unk021ba204;
typedef Ov000Texture Unk021b9034;

extern void func_ov000_021ba204(Unk021ba204 *obj, Unk021b9034 *arg1);

void func_ov000_021bb318(Ov000Object *obj, Ov000Texture *texture) {
    MI_CpuClear32(obj, sizeof(*obj));
    func_ov000_021ba204(obj, texture);
    obj->unkD0_18 = 1;
    obj->unkD0_0 = 0x10;
}
