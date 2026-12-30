#include "../game/ov000_object.h"
#include "../game/ov011_shared.h"
#include "../game/ov000_shared.h"

void func_ov011_0227c568(void) {
    Ov011_0227b6c8 *ptr = &data_ov011_02290328;

    if (data_ov011_02291328.unkd74_1 == 1 && ptr->unk1a04.unk370_5 == 0) {
        return;
    }
    func_ov000_021b9508(&ptr->unk20f8, 0);
}
