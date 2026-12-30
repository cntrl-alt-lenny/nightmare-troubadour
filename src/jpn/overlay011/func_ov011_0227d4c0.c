#include "../game/ov000_object.h"
#include "../game/ov011_shared.h"
#include "../game/ov000_shared.h"

typedef struct {
    u8 x;
    u8 y;
} UnkPosition;

typedef struct {
    UnkPosition unk0[8];
} UnkStruct_0226c034;

typedef struct {
    UnkPosition unk0[6];
} UnkStruct_0226c01c;

typedef struct {
    UnkPosition unk0[3];
} UnkStruct_0226bffc;

extern const UnkStruct_0226c034 data_ov011_02280ca0;
extern const UnkStruct_0226c01c data_ov011_02280c7c;
extern const UnkStruct_0226bffc data_ov011_02280c5c;
extern const u8 data_ov011_02280838[];
extern const u8 data_ov011_02280834[];

extern int func_ov011_02274104(Ov000Object *obj, int, int, int);
extern void func_ov000_021b94a8(Ov000Object *obj, int x, int y);
extern void func_ov011_0227d844(void);
extern void func_ov000_021b7e30(Ov000Object *obj);

int func_ov011_0227d4c0(int arg0) {
    int x = data_ov011_02292328.unk32c_0;
    int y = data_ov011_02292328.unk32c_9;
    Ov011_0227b6c8 *ptr = &data_ov011_02290328;

    switch (arg0) {
    case 2: {
        UnkStruct_0226c034 first = data_ov011_02280ca0;
        u32 i;

        for (i = 0; i < 8; i++) {
            Ov000Object *obj = &ptr->unkdc[i];

            func_ov011_02274104(obj, 0, 4, i);
            func_ov000_021b94a8(obj, (x + first.unk0[i].x) * 0x1000, (y + first.unk0[i].y) * 0x1000);
            func_ov000_021b9508(obj, 1);
            func_ov000_021b942c(obj, 4);
        }
        func_ov011_0227d844();
        {
            UnkStruct_0226c01c second = data_ov011_02280c7c;

            u32 i;

            for (i = 0; i < 6; i++) {
                Ov000Object *obj = &ptr->unkb2c[i];

                func_ov011_02274104(obj, 0, 1, data_ov011_02280838[i] - 1);
                func_ov000_021b94a8(obj, (x + second.unk0[i].x) * 0x1000, (y + second.unk0[i].y) * 0x1000);
                func_ov000_021b9508(obj, 1);
                func_ov000_021b942c(obj, 4);
            }
        }
        {
            UnkStruct_0226bffc third = data_ov011_02280c5c;
            u32 i;

            for (i = 0; i < 3; i++) {
                Ov000Object *obj = &ptr->unk1054[i];

                func_ov011_02274104(obj, 0, 1, data_ov011_02280834[i] - 1);
                func_ov000_021b94a8(obj, (x + third.unk0[i].x) * 0x1000, (y + third.unk0[i].y) * 0x1000);
                func_ov000_021b9508(obj, 1);
                func_ov000_021b942c(obj, 4);
            }
        }
        return 1;
    }
    case 5:
        return 1;
    case 10: {
        u32 i, j, k, l;

        for (i = 0; i < 8; i++) {
            func_ov000_021b7e30(&ptr->unkdc[i]);
        }
        for (j = 0; j < 4; j++) {
            func_ov000_021b7e30(&ptr->unk7bc[j]);
        }
        for (k = 0; k < 6; k++) {
            func_ov000_021b7e30(&ptr->unkb2c[k]);
        }
        for (l = 0; l < 3; l++) {
            func_ov000_021b7e30(&ptr->unk1054[l]);
        }
        return 1;
    }
    default:
        return 1;
    case 1:
        return 0;
    }
}
