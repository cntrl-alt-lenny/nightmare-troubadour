#include "game/ov000_object.h"
#include "game/ov011_shared.h"

extern Ov011_0227c6c8 data_ov011_0227c6c8;
extern Ov011_0227b6c8 data_ov011_0227b6c8;
extern void func_ov000_021bb6b4(Ov000Object *obj, unsigned int value);

void func_ov011_02267758(void) {
    Ov011_0227b6c8 *ptr = &data_ov011_0227b6c8;

    if (data_ov011_0227c6c8.unkd74_1 == 1 && ptr->unk1a04.unk370_5 == 0) {
        return;
    }
    func_ov000_021bb6b4(&ptr->unk20f8, 0);
}
