typedef unsigned char u8;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} UnkRect;

typedef struct {
    UnkRect unk0[5];
} UnkStruct_0226c078;

typedef struct {
    char pad0[0x54];
    void *unk54;
    int *unk58;
    char pad5c[0x58];
    int unkb4;
} Model;

typedef struct {
    u8 pad0[0x22b0];
    int *unk22b0;
} UnkStruct_0227b6c8;

extern const UnkStruct_0226c078 data_ov011_0226c078;
extern UnkStruct_0227b6c8 data_ov011_0227b6c8;
extern void func_ov000_021ba008(Model *model, int *res);
extern void func_ov000_021bb628(Model *model, int x, int y, int width, int height);
/* Defined with (void); it passes r0-r2 on to its callee. */
extern void func_ov000_021bb5c0(Model *model, int width, int height);
extern void func_ov011_0225f2c4(Model *model, int, int, int);

void func_ov011_02269128(Model *model, unsigned int index, int arg2) {
    UnkStruct_0226c078 rects = data_ov011_0226c078;
    int width;
    int height;
    UnkStruct_0227b6c8 *work = &data_ov011_0227b6c8;

    if (arg2 == 0 || index <= 1) {
        func_ov000_021ba008(model, work->unk22b0);
        height = rects.unk0[index].unk3 << 12;
        width = rects.unk0[index].unk2 << 12;
        func_ov000_021bb628(model, rects.unk0[index].unk0 << 12, rects.unk0[index].unk1 << 12, width, height);
        func_ov000_021bb5c0(model, width, height);
        return;
    }
    switch (index) {
    case 2:
    case 4:
        func_ov011_0225f2c4(model, 0, 0x1f, 0);
        return;
    case 3:
        func_ov011_0225f2c4(model, 0, 0x20, 0);
        return;
    }
}
