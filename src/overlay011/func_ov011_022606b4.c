typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct {
    int x;
    int y;
    int z;
} Vec3;

typedef struct {
    char pad0[0x54];
    void *unk54;
    char pad58[0xc];
    Vec3 unk64;
    char pad70[0x6c];
} Object;

typedef struct {
    Object unk0[25];
    char pad157c[0xc];
    u8 unk1588;
    u8 unk1589;
    char pad158a[2];
} Ov011Row;

typedef struct {
    char pad0[0x9e4];
    u32 unk9e4_0 : 1;
    u32 unk9e4_1 : 4;
    u32 unk9e4_5 : 27;
    char pad9e8[8];
    u32 unk9f0_0 : 16;
    u32 unk9f0_16 : 3;
    u32 unk9f0_19 : 13;
} Ov011_0227906c;

typedef struct {
    Ov011Row unk0[4];
    char pad5630[0x73a8];
    int unkc9d8;
    int unkc9dc;
    int unkc9e0;
    u32 unkc9e4_0 : 5;
    int unkc9e4_5 : 16;
    u32 unkc9e4_21 : 11;
    s16 unkc9e8;
} Ov011_0226d06c;

extern Ov011_0227906c data_ov011_0227906c;
extern Ov011_0226d06c data_ov011_0226d06c;

extern void Touch_GetPoint(int *x, int *y);
/* Other sources declare fewer parameters for the next three, but r0 and r1
   are both set here before each call. */
extern int func_0203aad4(void *obj, int value);
extern void func_0203ab1c(void *obj, int value);
extern void func_ov000_021bb5d8(Object *obj, int value);
extern int func_ov000_021bb1ec(Object *obj);

void func_ov011_022606b4(void) {
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    Ov011Row *row = &work->unk0[(data_ov011_0227906c.unk9f0_16 + data_ov011_0227906c.unk9e4_1 - 1) & 3];
    Object *obj = row->unk0;
    Vec3 saved[25];
    int x;
    int y;
    int i;
    void *model;

    Touch_GetPoint(&x, &y);
    for (i = 0; i < 25; i++) {
        saved[i] = row->unk0[i].unk64;
        row->unk0[i].unk64.x += (x - row->unk1588 - work->unkc9d8 + work->unkc9e4_5) << 12;
        row->unk0[i].unk64.y += (work->unkc9e8 + (y - row->unk1589 - work->unkc9dc)) << 12;
    }
    for (i = 0; i < 25; obj++, i++) {
        model = obj->unk54;
        func_0203aad4(model, 0x10);
        func_0203ab1c(model, 1);
        func_ov000_021bb5d8(obj, 10);
        func_ov000_021bb1ec(obj);
        func_0203aad4(model, 0x1f);
        func_0203ab1c(model, 0);
        func_ov000_021bb5d8(obj, 0x6c);
    }
    for (i = 0; i < 25; i++) {
        row->unk0[i].unk64 = saved[i];
    }
}
