typedef unsigned char u8;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} UnkRect;

typedef struct {
    UnkRect unk0[4];
} UnkStruct_0226c054;

typedef struct {
    char pad0[0x54];
    void *unk54;
    int *unk58;
    char pad5c[0x58];
    int unkb4;
} Model;

typedef struct {
    u8 pad0[0x2b0];
    int *unk2b0;
} UnkStruct_0227d6c8;

extern const UnkStruct_0226c054 data_ov011_0226c054;
extern UnkStruct_0227d6c8 data_ov011_0227d6c8;
extern void func_ov000_021ba008(Model *model, int *res);
extern void func_ov000_021bb628(Model *model, int x, int y, int width, int height);
/* Defined with (void); it passes r0-r2 on to its callee. */
extern void func_ov000_021bb5c0(Model *model, int width, int height);

void func_ov011_0226907c(Model *model, int index) {
    UnkStruct_0226c054 rects = data_ov011_0226c054;
    int width;
    int height;

    func_ov000_021ba008(model, data_ov011_0227d6c8.unk2b0);
    index--;
    height = rects.unk0[index].unk3 << 12;
    width = rects.unk0[index].unk2 << 12;
    func_ov000_021bb628(model, rects.unk0[index].unk0 << 12, rects.unk0[index].unk1 << 12, width, height);
    func_ov000_021bb5c0(model, width, height);
}
