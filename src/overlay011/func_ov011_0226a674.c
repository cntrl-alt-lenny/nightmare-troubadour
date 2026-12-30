#include "game/ov000_core.h"
#include "game/ov011_shared.h"

extern Ov011_0227b6c8 data_ov011_0227b6c8;
extern Ov000Button data_ov011_0227d97c[];
extern char *func_ov000_021b6458(Ov000Button *self);
extern void func_ov000_021b643c(Ov000Button *item);

int func_ov011_0226a674(void)
{
    Ov011_0227b6c8 *ptr;
    Ov000Button *item;
    u32 i;
    int result;

    result = 0;
    ptr = &data_ov011_0227b6c8;
    item = data_ov011_0227d97c;
    for (i = 0; i < 6; i++, item++) {
        if (func_ov000_021b6458(item)) {
            func_ov000_021b643c(item);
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
