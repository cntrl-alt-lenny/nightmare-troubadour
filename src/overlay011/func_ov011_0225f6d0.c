typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xd0];
    u32 unkD0 : 8;
    u32 unkD1 : 8;
    u32 unkD2_0 : 1;
    u32 unkD2_1 : 1;
    u32 unkD2_2 : 1;
    u32 unkD2_3 : 1;
    u8 padD4[8];
} Obj;

typedef struct {
    Obj unk0[4];
    char pad370[4];
    int unk374;
    int unk378;
    int unk37c;
    int unk380;
} ObjGroup;

typedef struct {
    int unk0[8];
} Offsets;

extern Offsets data_ov011_0226bc58;
extern int data_ov011_0226c2e0;

extern int func_ov000_021bb228(Obj *obj);
extern u32 func_ov000_021bb6e8(Obj *self);
extern void func_ov000_021bb654(Obj *self, int x, int y);

void func_ov011_0225f6d0(ObjGroup *group) {
    Offsets offsets = data_ov011_0226bc58;
    int x = group->unk374;
    int y = group->unk378;
    int stepX = group->unk37c;
    int stepY = group->unk380;
    int i;

    for (i = 0; i < sizeof(group->unk0) / sizeof(group->unk0[0]); i++) {
        Obj *obj = &group->unk0[i];
        int offsetX = (data_ov011_0226c2e0 & 8) ? 0 : offsets.unk0[i * 2];
        int offsetY = (data_ov011_0226c2e0 & 8) ? 0 : offsets.unk0[i * 2 + 1];

        func_ov000_021bb228(obj);
        if (func_ov000_021bb6e8(obj) == 0) {
            func_ov000_021bb654(obj, (x + offsetX + stepX * (i % 2)) << 12,
                                (y + offsetY + stepY * (i / 2)) << 12);
        }
    }
    data_ov011_0226c2e0++;
    data_ov011_0226c2e0 &= 0x1f;
}
