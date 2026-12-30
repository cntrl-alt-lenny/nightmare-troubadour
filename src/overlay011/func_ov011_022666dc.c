#include "game/ov000_object.h"
#include "game/ov000_shared.h"
#include "game/ov000_core.h"
#include "game/ov011_shared.h"

#define ARRAY_COUNT(array) (sizeof(array) / sizeof((array)[0]))

typedef struct {
    const char *paths[1];
} PathList;

extern const PathList data_ov011_0226bfe0;
extern void *func_02006d98(const char *path, int mode);
extern int func_ov000_021b92ac(Ov000Texture *arg0);
extern void func_ov011_0226a1a8(Ov011_0226a278 *self);
extern void func_ov011_02266a7c(void);
extern void func_ov011_02268360(void);
extern void func_ov011_02267968(void);
extern int Ov000_IsFadeOver(void);
extern void func_ov011_02266c0c(void);
extern void func_ov011_0226a8e0(void);
extern int func_ov011_0226554c(void);
extern unsigned int func_ov011_02260584(void);
extern void func_ov011_022630a0(void);
extern u32 func_ov011_02263070(void);
extern void func_ov011_0226472c(int index, int value);
extern void func_ov011_022648e0(int value, int param1);
extern void func_ov011_0226ac9c(void);
extern unsigned int func_ov000_021bb6c0(Ov000Object *obj);
extern u32 func_ov011_0226ac84(void);
extern void func_ov011_02269c04(Ov011_0226a278 *self);
extern void func_ov011_02267694(void);
extern int func_ov000_021bb228(Ov000Object *obj);

int func_ov011_022666dc(void) {
    Ov011_0227b6c8 *ptr = &data_ov011_0227b6c8;
    int i;

    switch (data_ov011_0227d6c8.unk330) {
    case 0:
        break;
    case 1: {
        PathList list;

        ptr->unk232c_19 = 1;
        ptr->unk2330_8 = 1;
        list = data_ov011_0226bfe0;
        for (i = 0; i < ARRAY_COUNT(ptr->unk22b0); i++) {
            ptr->unk22b0[i] = func_ov000_021b9650(0, func_02006d98(list.paths[i], 4));
            func_ov000_021b92ac(ptr->unk22b0[i]);
        }
        ptr->unk2330_0++;
        break;
    }
    case 2:
        func_ov011_0226a1a8(&ptr->unk1a04);
        func_ov011_02266a7c();
        func_ov000_021bb6b4(&ptr->unk1d88[4], 0);
        func_ov011_02268360();
        func_ov011_02267968();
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
                func_ov000_021b64ac(&ptr->unk22b4[i]);
            }
        }
        func_ov011_02266c0c();
        break;
    case 6:
        func_ov011_02266c0c();
        break;
    case 7:
        ptr->unk2334_9++;
        if (ptr->unk2334_9 == 0x20) {
            ptr->unk2334_9 = 0;
            func_ov011_0226a8e0();
            func_ov011_0226554c();
            if (func_ov011_02260584() == 2) {
                func_ov011_022630a0();
                func_ov011_0226472c(func_ov011_02263070(), 1);
            } else {
                func_ov011_022648e0(1, 1);
            }
            func_ov011_0226ac9c();
        } else if ((ptr->unk2334_9 & 3) == 0) {
            func_ov000_021bb6b4(&ptr->unk1d88[4], func_ov000_021bb6c0(&ptr->unk1d88[4]) ^ 1);
        }
        break;
    }
    if (func_ov011_0226ac84()) {
        int j;
        int k;
        int m;
        Ov000Object *obj;
        Ov011_0227b6c8Part12E8 *entry;
        Ov011_0227b6c8Part1840 *pair;

        switch (ptr->unk2330_0) {
        case 5:
            func_ov011_02269c04(&ptr->unk1a04);
            break;
        case 6:
            func_ov011_02269244(&ptr->unk1a04);
            break;
        }
        func_ov011_02267694();
        func_ov000_021bb228(&ptr->unk0);
        obj = ptr->unkdc;
        for (m = 0; m < ARRAY_COUNT(ptr->unkdc); m++, obj++) {
            func_ov000_021bb228(obj);
        }
        for (i = 0; i < ARRAY_COUNT(ptr->unk7bc); i++) {
            func_ov000_021bb228(&ptr->unk7bc[i]);
        }
        for (i = 0; i < ARRAY_COUNT(ptr->unkb2c); i++) {
            func_ov000_021bb228(&ptr->unkb2c[i]);
        }
        for (i = 0; i < ARRAY_COUNT(ptr->unk1054); i++) {
            func_ov000_021bb228(&ptr->unk1054[i]);
        }
        entry = ptr->unk12e8;
        for (j = 0; j < ARRAY_COUNT(ptr->unk12e8); j++, entry++) {
            func_ov000_021bb228(&entry->unk0);
        }
        for (i = 0; i < ARRAY_COUNT(ptr->unk1d88); i++) {
            func_ov000_021bb228(&ptr->unk1d88[i]);
        }
        pair = ptr->unk1840;
        for (k = 0; k < ARRAY_COUNT(ptr->unk1840); k++, pair++) {
            func_ov000_021bb228(&pair->unk0);
            func_ov000_021bb228(&pair->unkdc);
        }
    }
    return 1;
}
