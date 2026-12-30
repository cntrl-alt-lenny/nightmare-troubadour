#include "../game/ov000_object.h"
#include "../game/ov000_shared.h"
#include "../game/ov000_core.h"
#include "../game/ov011_shared.h"

extern void func_ov011_02280098(Ov011_0226a278 *self);

#define ARRAY_COUNT(array) (sizeof(array) / sizeof((array)[0]))

typedef struct {
    const char *paths[1];
} PathList;

extern const PathList data_ov011_02282e20;
extern void *func_02006cbc(const char *path, int mode);
extern int func_ov000_021b7200(Ov000Texture *arg0);
extern void func_ov011_02280ffc(Ov011_0226a278 *self);
extern void func_ov011_0227da6c(void);
extern void func_ov011_0227f27c(void);
extern void func_ov011_0227e958(void);
extern int Ov000_IsFadeOver(void);
extern void func_ov011_0227dbfc(void);
extern void func_ov011_02281734(void);
extern int func_ov011_0227c56c(void);
extern unsigned int func_ov011_022775a4(void);
extern void func_ov011_0227a0c0(void);
extern u32 func_ov011_0227a090(void);
extern void func_ov011_0227b74c(int index, int value);
extern void func_ov011_0227b900(int value, int param1);
extern void func_ov011_02281af0(void);
extern unsigned int func_ov000_021b9614(Ov000Object *obj);
extern u32 func_ov011_02281ad8(void);
extern void func_ov011_02280a58(Ov011_0226a278 *self);
extern void func_ov011_0227e684(void);
extern int func_ov000_021b917c(Ov000Object *obj);

int func_ov011_0227d6cc(void) {
    Ov011_0227b6c8 *ptr = &data_ov011_02292508;
    int i;

    switch (data_ov011_02294508.unk330) {
    case 0:
        break;
    case 1: {
        PathList list;

        ptr->unk232c_19 = 1;
        ptr->unk2330_8 = 1;
        list = data_ov011_02282e20;
        for (i = 0; i < ARRAY_COUNT(ptr->unk22b0); i++) {
            ptr->unk22b0[i] = func_ov000_021b75a4(0, func_02006cbc(list.paths[i], 4));
            func_ov000_021b7200(ptr->unk22b0[i]);
        }
        ptr->unk2330_0++;
        break;
    }
    case 2:
        func_ov011_02280ffc(&ptr->unk1a04);
        func_ov011_0227da6c();
        func_ov000_021b9608(&ptr->unk1d88[4], 0);
        func_ov011_0227f27c();
        func_ov011_0227e958();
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
                func_ov000_021b440c(&ptr->unk22b4[i]);
            }
        }
        func_ov011_0227dbfc();
        break;
    case 6:
        func_ov011_0227dbfc();
        break;
    case 7:
        ptr->unk2334_9++;
        if (ptr->unk2334_9 == 0x20) {
            ptr->unk2334_9 = 0;
            func_ov011_02281734();
            func_ov011_0227c56c();
            if (func_ov011_022775a4() == 2) {
                func_ov011_0227a0c0();
                func_ov011_0227b74c(func_ov011_0227a090(), 1);
            } else {
                func_ov011_0227b900(1, 1);
            }
            func_ov011_02281af0();
        } else if ((ptr->unk2334_9 & 3) == 0) {
            func_ov000_021b9608(&ptr->unk1d88[4], func_ov000_021b9614(&ptr->unk1d88[4]) ^ 1);
        }
        break;
    }
    if (func_ov011_02281ad8()) {
        int j;
        int k;
        int m;
        Ov000Object *obj;
        Ov011_0227b6c8Part12E8 *entry;
        Ov011_0227b6c8Part1840 *pair;

        switch (ptr->unk2330_0) {
        case 5:
            func_ov011_02280a58(&ptr->unk1a04);
            break;
        case 6:
            func_ov011_02280098(&ptr->unk1a04);
            break;
        }
        func_ov011_0227e684();
        func_ov000_021b917c(&ptr->unk0);
        obj = ptr->unkdc;
        for (m = 0; m < ARRAY_COUNT(ptr->unkdc); m++, obj++) {
            func_ov000_021b917c(obj);
        }
        for (i = 0; i < ARRAY_COUNT(ptr->unk7bc); i++) {
            func_ov000_021b917c(&ptr->unk7bc[i]);
        }
        for (i = 0; i < ARRAY_COUNT(ptr->unkb2c); i++) {
            func_ov000_021b917c(&ptr->unkb2c[i]);
        }
        for (i = 0; i < ARRAY_COUNT(ptr->unk1054); i++) {
            func_ov000_021b917c(&ptr->unk1054[i]);
        }
        entry = ptr->unk12e8;
        for (j = 0; j < ARRAY_COUNT(ptr->unk12e8); j++, entry++) {
            func_ov000_021b917c(&entry->unk0);
        }
        for (i = 0; i < ARRAY_COUNT(ptr->unk1d88); i++) {
            func_ov000_021b917c(&ptr->unk1d88[i]);
        }
        pair = ptr->unk1840;
        for (k = 0; k < ARRAY_COUNT(ptr->unk1840); k++, pair++) {
            func_ov000_021b917c(&pair->unk0);
            func_ov000_021b917c(&pair->unkdc);
        }
    }
    return 1;
}
