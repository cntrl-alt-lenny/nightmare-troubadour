#include "game/ov000_object.h"

typedef struct {
    char pad0[0x9ec];
    unsigned int unk9ec_0 : 16;
    unsigned int unk9ec_16 : 4;
    unsigned int unk9ec_20 : 8;
    unsigned int unk9ec_28 : 4;
} Work;

extern Work data_ov011_0227906c;
extern Ov000Object data_ov011_02279968;
/* Its own source declares no parameters, but it hands r0 and r1 on to
   func_ov000_021ba2b4(Ov000Object *, unsigned int). */
extern void func_ov000_021bb6b4(Ov000Object *obj, unsigned int value);

void func_ov011_02261b54(void)
{
    data_ov011_0227906c.unk9ec_28 = 0;
    func_ov000_021bb6b4(&data_ov011_02279968, 0);
}
