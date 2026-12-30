#include "game/ov011_shared.h"

typedef struct {
    u8 pad0[8];
    u8 unk8;
    u8 pad9[0xb];
} Ov000Item;

extern Ov011_0227b6c8 data_ov011_0227b6c8;
extern Ov000Item data_ov011_0227d97c[];
extern char *func_ov000_021b6458(Ov000Item *self);
extern void func_ov000_021b643c(Ov000Item *item);

int func_ov011_0226a674(void)
{
    Ov011_0227b6c8 *ptr;
    Ov000Item *item;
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
