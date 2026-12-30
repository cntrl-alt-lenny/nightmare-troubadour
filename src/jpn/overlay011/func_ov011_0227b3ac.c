#include "../game/ov000_object.h"
#include "../game/ov011_shared.h"

#define ARRAY_COUNT(array) (sizeof(array) / sizeof((array)[0]))

extern Ov000Object data_ov011_02291d2c[];
extern Ov000Object data_ov011_02290404[8];
extern void func_ov011_0227eeb8(Ov000Object *objs);
extern int func_ov000_021b9040(Ov000Object *obj);

int func_ov011_0227b3ac(void) {
    int j;
    int k;
    Ov011_0227b6c8Part12E8 *entry;
    Ov011_0227b6c8Part1840 *pair;
    int i;
    Ov011_0227b6c8 *ptr = &data_ov011_02290328;

    func_ov011_0227eeb8(data_ov011_02291d2c);
    func_ov000_021b9040(&ptr->unk0);
    for (i = 0; i < ARRAY_COUNT(data_ov011_02290404); i++) {
        func_ov000_021b9040(&data_ov011_02290404[i]);
    }
    for (i = 0; i < ARRAY_COUNT(ptr->unk7bc); i++) {
        func_ov000_021b9040(&ptr->unk7bc[i]);
    }
    for (i = 0; i < ARRAY_COUNT(ptr->unkb2c); i++) {
        func_ov000_021b9040(&ptr->unkb2c[i]);
    }
    for (i = 0; i < ARRAY_COUNT(ptr->unk1054); i++) {
        func_ov000_021b9040(&ptr->unk1054[i]);
    }
    entry = ptr->unk12e8;
    for (j = 0; j < ARRAY_COUNT(ptr->unk12e8); j++, entry++) {
        func_ov000_021b9040(&entry->unk0);
    }
    for (i = 0; i < ARRAY_COUNT(ptr->unk1d88); i++) {
        func_ov000_021b9040(&ptr->unk1d88[i]);
    }
    pair = ptr->unk1840;
    for (k = 0; k < ARRAY_COUNT(ptr->unk1840); k++, pair++) {
        func_ov000_021b9040(&pair->unk0);
        func_ov000_021b9040(&pair->unkdc);
    }
    return 1;
}
