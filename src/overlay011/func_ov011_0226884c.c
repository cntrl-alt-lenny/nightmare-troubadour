typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    char pad0[0x54];
    void *unk54;
    int unk58;
    char pad5c[0x58];
    u32 unkb4_0 : 1;
    u32 unkb4_1 : 1;
    char padb8[0x24];
} Obj;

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

typedef struct {
    u8 pad0[0x32c];
    int unk32c_0 : 9;
    int unk32c_9 : 9;
} UnkStruct_0227d6c8;

typedef struct {
    Obj unk0;
    Obj unkdc[8];
    Obj unk7bc[4];
    Obj unkb2c[6];
    Obj unk1054[3];
} UnkStruct_0227b6c8;

extern UnkStruct_0227d6c8 data_ov011_0227d6c8;
extern UnkStruct_0227b6c8 data_ov011_0227b6c8;
extern const UnkStruct_0226c034 data_ov011_0226c034;
extern const UnkStruct_0226c01c data_ov011_0226c01c;
extern const UnkStruct_0226bffc data_ov011_0226bffc;
extern const u8 data_ov011_0226bbc4[];
extern const u8 data_ov011_0226bbc0[];

extern int func_ov011_0225f2c4(Obj *obj, int, int, int);
extern void func_ov000_021bb654(Obj *obj, int x, int y);
/* Defined with (void); they pass r0 and r1 on to their callees. */
extern void func_ov000_021bb6b4(Obj *obj, u32 value);
extern void func_ov000_021bb5d8(Obj *obj, int value);
extern void func_ov011_02268bd0(void);
extern void func_ov000_021b9fdc(Obj *obj);

int func_ov011_0226884c(int arg0) {
    int x = data_ov011_0227d6c8.unk32c_0;
    int y = data_ov011_0227d6c8.unk32c_9;
    UnkStruct_0227b6c8 *ptr = &data_ov011_0227b6c8;

    switch (arg0) {
    case 2: {
        UnkStruct_0226c034 first = data_ov011_0226c034;
        u32 i;

        for (i = 0; i < 8; i++) {
            Obj *obj = &ptr->unkdc[i];

            func_ov011_0225f2c4(obj, 0, 4, i);
            func_ov000_021bb654(obj, (x + first.unk0[i].x) << 12, (y + first.unk0[i].y) << 12);
            func_ov000_021bb6b4(obj, 1);
            func_ov000_021bb5d8(obj, 4);
        }
        func_ov011_02268bd0();
        {
            UnkStruct_0226c01c second = data_ov011_0226c01c;

            u32 i;

            for (i = 0; i < 6; i++) {
                Obj *obj = &ptr->unkb2c[i];

                func_ov011_0225f2c4(obj, 0, 1, data_ov011_0226bbc4[i] - 1);
                func_ov000_021bb654(obj, (x + second.unk0[i].x) << 12, (y + second.unk0[i].y) << 12);
                func_ov000_021bb6b4(obj, 1);
                func_ov000_021bb5d8(obj, 4);
            }
        }
        {
            UnkStruct_0226bffc third = data_ov011_0226bffc;
            u32 i;

            for (i = 0; i < 3; i++) {
                Obj *obj = &ptr->unk1054[i];

                func_ov011_0225f2c4(obj, 0, 1, data_ov011_0226bbc0[i] - 1);
                func_ov000_021bb654(obj, (x + third.unk0[i].x) << 12, (y + third.unk0[i].y) << 12);
                func_ov000_021bb6b4(obj, 1);
                func_ov000_021bb5d8(obj, 4);
            }
        }
        return 1;
    }
    case 5:
        return 1;
    case 10: {
        u32 i, j, k, l;

        for (i = 0; i < 8; i++) {
            func_ov000_021b9fdc(&ptr->unkdc[i]);
        }
        for (j = 0; j < 4; j++) {
            func_ov000_021b9fdc(&ptr->unk7bc[j]);
        }
        for (k = 0; k < 6; k++) {
            func_ov000_021b9fdc(&ptr->unkb2c[k]);
        }
        for (l = 0; l < 3; l++) {
            func_ov000_021b9fdc(&ptr->unk1054[l]);
        }
        return 1;
    }
    default:
        return 1;
    case 1:
        return 0;
    }
}
