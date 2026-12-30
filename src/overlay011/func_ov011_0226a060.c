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
    int unk0[8];
} Offsets;

extern Offsets data_ov011_0226c0bc;
extern int data_ov011_0227b6c4;

extern void func_ov000_021bb6b4(Obj *obj, unsigned int value);
extern int func_ov000_021bb228(Obj *obj);
extern u32 func_ov000_021bb6e8(Obj *self);
extern void func_ov000_021bb654(Obj *self, int x, int y);

void func_ov011_0226a060(Obj *objs, int x, int y, int stepX, int stepY) {
    Offsets offsets = data_ov011_0226c0bc;
    int i;

    for (i = 0; i < sizeof(offsets.unk0) / sizeof(offsets.unk0[0]) / 2; i++) {
        Obj *obj = &objs[i];
        int offsetX = (data_ov011_0227b6c4 & 8) ? 0 : offsets.unk0[i * 2];
        int offsetY = (data_ov011_0227b6c4 & 8) ? 0 : offsets.unk0[i * 2 + 1];

        func_ov000_021bb6b4(obj, 1);
        func_ov000_021bb228(obj);
        if (func_ov000_021bb6e8(obj) == 0) {
            func_ov000_021bb654(obj, (x + offsetX + stepX * (i % 2)) << 12,
                                (y + offsetY + stepY * (i / 2)) << 12);
        }
    }
    data_ov011_0227b6c4++;
    data_ov011_0227b6c4 &= 0x1f;
}
