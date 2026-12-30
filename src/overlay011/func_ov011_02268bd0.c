typedef unsigned char u8;

typedef struct {
    u8 unk0;
    u8 unk1;
} UnkPoint;

typedef struct {
    u8 pad0[0xdc];
} Model;

typedef struct {
    u8 pad0[0x32c];
    int unk32c_0 : 9;
    int unk32c_9 : 9;
    int unk32c_18 : 14;
} UnkStruct_0227d6c8;

typedef struct {
    u8 pad0[0x2330];
    int unk2330_0 : 18;
    int unk2330_18 : 5;
    unsigned int unk2330_23 : 8;
    unsigned int unk2330_31 : 1;
} UnkStruct_0227b6c8;

extern Model data_ov011_0227be84[4];
extern UnkStruct_0227d6c8 data_ov011_0227d6c8;
extern UnkStruct_0227b6c8 data_ov011_0227b6c8;
extern const UnkPoint data_ov011_0226c014[4];
extern const u8 data_ov011_0226bfe4[4];
extern const u8 data_ov011_0226bfe8[4];
extern int func_ov011_0225f2c4(Model *model, int arg1, int index, int arg3);
extern void func_ov000_021bb654(Model *model, int x, int y);
extern void func_ov000_021bb6b4(Model *model, int value);
extern void func_ov000_021bb5d8(Model *model, int value);

typedef struct {
    UnkPoint unk0[4];
} UnkPoints;

typedef struct {
    u8 unk0[4];
} UnkBytes;

void func_ov011_02268bd0(void) {
    int x = data_ov011_0227d6c8.unk32c_0;
    int y = data_ov011_0227d6c8.unk32c_9;
    UnkPoints points = *(const UnkPoints *)data_ov011_0226c014;
    UnkBytes unk14 = *(const UnkBytes *)data_ov011_0226bfe4;
    UnkStruct_0227b6c8 *work = &data_ov011_0227b6c8;
    unsigned int i;

    for (i = 0; i < 4; i++) {
        Model *model = &data_ov011_0227be84[i];

        if (work->unk2330_23 != 0 && work->unk2330_18 == i + 1) {
            UnkBytes unk18 = *(const UnkBytes *)data_ov011_0226bfe8;

            func_ov011_0225f2c4(model, 0, unk18.unk0[i], work->unk2330_23 - 1);
        } else {
            func_ov011_0225f2c4(model, 0, 3, unk14.unk0[i] - 1);
        }
        func_ov000_021bb654(model, (x + points.unk0[i].unk0) << 12, (y + points.unk0[i].unk1) << 12);
        func_ov000_021bb6b4(model, 1);
        func_ov000_021bb5d8(model, 4);
    }
}
