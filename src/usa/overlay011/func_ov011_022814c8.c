#include "../game/ov000_core.h"
#include "../game/ov011_shared.h"

extern Ov000Button data_ov011_022947bc[];

int func_ov011_022814c8(void)
{
    Ov011_0227b6c8 *ptr;
    Ov000Button *item;
    u32 i;
    int result;

    result = 0;
    ptr = &data_ov011_02292508;
    item = data_ov011_022947bc;
    for (i = 0; i < 6; i++, item++) {
        if (func_ov000_021b43b8(item)) {
            func_ov000_021b439c(item);
            switch (i) {
            case 0:
                ptr->unk1a04.unk370_1 = 2;
                ptr->unk1a04.unk370_5 = 0;
                result = 1;
                break;
            case 1:
                ptr->unk1a04.unk370_1 = 3;
                ptr->unk1a04.unk370_5 = 0;
                result = 1;
                break;
            case 2:
                ptr->unk1a04.unk370_1 = 4;
                ptr->unk1a04.unk370_5 = 0;
                result = 1;
                break;
            case 3:
                ptr->unk1a04.unk370_1 = 0;
                ptr->unk1a04.unk370_5 = 0;
                result = 1;
                break;
            case 4:
                ptr->unk1a04.unk370_1 = 0;
                ptr->unk1a04.unk370_5 = 0;
                result = 1;
                break;
            case 5:
                ptr->unk1a04.unk370_1 = 1;
                ptr->unk1a04.unk370_5 = 0;
                result = 1;
                break;
            }
        }
        if (result) {
            break;
        }
    }
    return result;
}
