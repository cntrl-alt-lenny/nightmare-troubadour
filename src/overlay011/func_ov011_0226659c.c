#include "game/ov000_object.h"
#include "game/ov011_shared.h"

#define ARRAY_COUNT(array) (sizeof(array) / sizeof((array)[0]))

extern Ov000Object data_ov011_0227d0cc[];
extern Ov011_0227b6c8 data_ov011_0227b6c8;
extern Ov000Object data_ov011_0227b7a4[8];
extern void func_ov011_0226a244(Ov000Object *objs);
extern int func_ov000_021bb1ec(Ov000Object *obj);

int func_ov011_0226659c(void) {
    int j;
    int k;
    Ov011_0227b6c8Part12E8 *entry;
    Ov011_0227b6c8Part1840 *pair;
    int i;
    Ov011_0227b6c8 *ptr = &data_ov011_0227b6c8;

    func_ov011_0226a244(data_ov011_0227d0cc);
    func_ov000_021bb1ec(&ptr->unk0);
    for (i = 0; i < ARRAY_COUNT(data_ov011_0227b7a4); i++) {
        func_ov000_021bb1ec(&data_ov011_0227b7a4[i]);
    }
    for (i = 0; i < ARRAY_COUNT(ptr->unk7bc); i++) {
        func_ov000_021bb1ec(&ptr->unk7bc[i]);
    }
    for (i = 0; i < ARRAY_COUNT(ptr->unkb2c); i++) {
        func_ov000_021bb1ec(&ptr->unkb2c[i]);
    }
    for (i = 0; i < ARRAY_COUNT(ptr->unk1054); i++) {
        func_ov000_021bb1ec(&ptr->unk1054[i]);
    }
    entry = ptr->unk12e8;
    for (j = 0; j < ARRAY_COUNT(ptr->unk12e8); j++, entry++) {
        func_ov000_021bb1ec(&entry->unk0);
    }
    for (i = 0; i < ARRAY_COUNT(ptr->unk1d88); i++) {
        func_ov000_021bb1ec(&ptr->unk1d88[i]);
    }
    pair = ptr->unk1840;
    for (k = 0; k < ARRAY_COUNT(ptr->unk1840); k++, pair++) {
        func_ov000_021bb1ec(&pair->unk0);
        func_ov000_021bb1ec(&pair->unkdc);
    }
    return 1;
}
