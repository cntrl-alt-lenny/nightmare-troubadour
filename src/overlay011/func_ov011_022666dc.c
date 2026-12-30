#include "game/ov000_object.h"

#define ARRAY_COUNT(array) (sizeof(array) / sizeof((array)[0]))

typedef struct {
    u8 pad0[8];
    u8 unk8;
    u8 pad9[0xb];
} Ov000Button;

typedef struct {
    Ov000Object unk0;
    u8 paddc[8];
} UnkE4;

typedef struct {
    Ov000Object unk0;
    Ov000Object unkdc;
    u8 pad1b8[8];
} Unk1c0;

typedef struct {
    Ov000Object unk0[4];
    u32 unk370;
    int unk374;
    int unk378;
    int unk37c;
    int unk380;
} UnkStruct_0227d0cc;

typedef struct {
    u8 pad0[0x330];
    u8 unk330;
} UnkStruct_0227d6c8;

typedef struct {
    Ov000Object unk0;
    Ov000Object unkdc[8];
    Ov000Object unk7bc[4];
    Ov000Object unkb2c[6];
    Ov000Object unk1054[3];
    UnkE4 unk12e8[6];
    Unk1c0 unk1840[1];
    Ov000Texture *unk1a00;
    UnkStruct_0227d0cc unk1a04;
    Ov000Object unk1d88[6];
    Ov000Texture *unk22b0[1];
    Ov000Button unk22b4[6];
    u32 unk232c_0 : 19;
    u32 unk232c_19 : 8;
    u32 unk232c_27 : 5;
    u32 unk2330_0 : 8;
    u32 unk2330_8 : 1;
    u32 unk2330_9 : 23;
    u32 unk2334_0 : 9;
    u32 unk2334_9 : 8;
    u32 unk2334_17 : 15;
} UnkStruct_0227b6c8;

typedef struct {
    const char *paths[1];
} PathList;

extern UnkStruct_0227d6c8 data_ov011_0227d6c8;
extern UnkStruct_0227b6c8 data_ov011_0227b6c8;
extern const PathList data_ov011_0226bfe0;
extern void *func_02006d98(const char *path, int mode);
extern Ov000Texture *func_ov000_021b9650(int unk0, void *file);
extern int func_ov000_021b92ac(Ov000Texture *arg0);
extern void func_ov011_0226a1a8(UnkStruct_0227d0cc *self);
extern void func_ov011_02266a7c(void);
extern void func_ov000_021bb6b4(Ov000Object *obj, int value);
extern void func_ov011_02268360(void);
extern void func_ov011_02267968(void);
extern int Ov000_IsFadeOver(void);
extern void func_ov000_021b64ac(Ov000Button *button);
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
extern void func_ov011_02269c04(UnkStruct_0227d0cc *self);
extern void func_ov011_02269244(UnkStruct_0227d0cc *self);
extern void func_ov011_02267694(void);
extern int func_ov000_021bb228(Ov000Object *obj);

int func_ov011_022666dc(void) {
    UnkStruct_0227b6c8 *ptr = &data_ov011_0227b6c8;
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
        UnkE4 *entry;
        Unk1c0 *pair;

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
