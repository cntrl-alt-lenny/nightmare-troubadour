#include "../game/ov015_shared.h"

typedef struct {
    u8 pad0[0xc];
    Ov015_02264150 unkC;
    u32 unk18_0 : 1;
} Unk02264150;

void func_ov015_0227b158(Ov015Entry *record, Ov015_02264150 *src) {
    Unk02264150 *obj = (Unk02264150 *)record;
    obj->unkC = *src;
    obj->unk18_0 = 1;
}
