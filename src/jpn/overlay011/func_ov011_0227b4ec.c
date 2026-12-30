#include "../game/ov000_object.h"
#include "../game/ov000_shared.h"
#include "../game/ov000_core.h"
#include "../game/ov011_shared.h"

extern void func_ov011_0227deb8(Ov011_0226a278 *self);

#define ARRAY_COUNT(array) (sizeof(array) / sizeof((array)[0]))

typedef struct {
    const char *paths[1];
} PathList;

extern const PathList data_ov011_02280c40;
extern void *func_02006c8c(const char *path, int mode);
extern int func_ov000_021b7100(Ov000Texture *arg0);
extern void func_ov011_0227ee1c(Ov011_0226a278 *self);
extern void func_ov011_0227b88c(void);
extern void func_ov011_0227d09c(void);
extern void func_ov011_0227c778(void);
extern int Ov000_IsFadeOver(void);
extern void func_ov011_0227ba1c(void);
extern void func_ov011_0227f554(void);
extern int func_ov011_0227a38c(void);
extern unsigned int func_ov011_022753c4(void);
extern void func_ov011_02277ee0(void);
extern u32 func_ov011_02277eb0(void);
extern void func_ov011_0227956c(int index, int value);
extern void func_ov011_02279720(int value, int param1);
extern void func_ov011_0227f910(void);
extern unsigned int func_ov000_021b9514(Ov000Object *obj);
extern u32 func_ov011_0227f8f8(void);
extern void func_ov011_0227e878(Ov011_0226a278 *self);
extern void func_ov011_0227c4a4(void);
extern int func_ov000_021b907c(Ov000Object *obj);

int func_ov011_0227b4ec(void) {
    Ov011_0227b6c8 *ptr = &data_ov011_02290328;
    int i;

    switch (data_ov011_02292328.unk330) {
    case 0:
        break;
    case 1: {
        PathList list;

        ptr->unk232c_19 = 1;
        ptr->unk2330_8 = 1;
        list = data_ov011_02280c40;
        for (i = 0; i < ARRAY_COUNT(ptr->unk22b0); i++) {
            ptr->unk22b0[i] = func_ov000_021b74a4(0, func_02006c8c(list.paths[i], 4));
            func_ov000_021b7100(ptr->unk22b0[i]);
        }
        ptr->unk2330_0++;
        break;
    }
    case 2:
        func_ov011_0227ee1c(&ptr->unk1a04);
        func_ov011_0227b88c();
        func_ov000_021b9508(&ptr->unk1d88[4], 0);
        func_ov011_0227d09c();
        func_ov011_0227c778();
        ptr->unk2330_0++;
        break;
    case 3:
        ptr->unk2330_0 += 2;
        break;
    case 4:
        break;
    case 5:
        if (Ov000_IsFadeOver()) {
            for (i = 0; i < ARRAY_COUNT(ptr->unk22b4); i++) {
                func_ov000_021b430c(&ptr->unk22b4[i]);
            }
        }
        func_ov011_0227ba1c();
        break;
    case 6:
        func_ov011_0227ba1c();
        break;
    case 7:
        ptr->unk2334_9++;
        if (ptr->unk2334_9 == 0x20) {
            ptr->unk2334_9 = 0;
            func_ov011_0227f554();
            func_ov011_0227a38c();
            if (func_ov011_022753c4() == 2) {
                func_ov011_02277ee0();
                func_ov011_0227956c(func_ov011_02277eb0(), 1);
            } else {
                func_ov011_02279720(1, 1);
            }
            func_ov011_0227f910();
        } else if ((ptr->unk2334_9 & 3) == 0) {
            func_ov000_021b9508(&ptr->unk1d88[4], func_ov000_021b9514(&ptr->unk1d88[4]) ^ 1);
        }
        break;
    }
    if (func_ov011_0227f8f8()) {
        int j;
        int k;
        int m;
        Ov000Object *obj;
        Ov011_0227b6c8Part12E8 *entry;
        Ov011_0227b6c8Part1840 *pair;

        switch (ptr->unk2330_0) {
        case 5:
            func_ov011_0227e878(&ptr->unk1a04);
            break;
        case 6:
            func_ov011_0227deb8(&ptr->unk1a04);
            break;
        }
        func_ov011_0227c4a4();
        func_ov000_021b907c(&ptr->unk0);
        obj = ptr->unkdc;
        for (m = 0; m < ARRAY_COUNT(ptr->unkdc); m++, obj++) {
            func_ov000_021b907c(obj);
        }
        for (i = 0; i < ARRAY_COUNT(ptr->unk7bc); i++) {
            func_ov000_021b907c(&ptr->unk7bc[i]);
        }
        for (i = 0; i < ARRAY_COUNT(ptr->unkb2c); i++) {
            func_ov000_021b907c(&ptr->unkb2c[i]);
        }
        for (i = 0; i < ARRAY_COUNT(ptr->unk1054); i++) {
            func_ov000_021b907c(&ptr->unk1054[i]);
        }
        entry = ptr->unk12e8;
        for (j = 0; j < ARRAY_COUNT(ptr->unk12e8); j++, entry++) {
            func_ov000_021b907c(&entry->unk0);
        }
        for (i = 0; i < ARRAY_COUNT(ptr->unk1d88); i++) {
            func_ov000_021b907c(&ptr->unk1d88[i]);
        }
        pair = ptr->unk1840;
        for (k = 0; k < ARRAY_COUNT(ptr->unk1840); k++, pair++) {
            func_ov000_021b907c(&pair->unk0);
            func_ov000_021b907c(&pair->unkdc);
        }
    }
    return 1;
}
