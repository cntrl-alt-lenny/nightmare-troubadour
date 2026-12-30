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
} UnkStruct;

typedef struct {
    u32 unk0_0 : 3;
    u32 unk0_3 : 4;
    u32 unk0_7 : 9;
    u32 unk0_16 : 9;
    u32 unk0_25 : 7;
    u8 pad4[2];
    u8 unk6;
} UnkParam;

extern UnkStruct data_ov011_02279360[];
/* Empty list: the known definition names only self, but r1 and r2 are set here too. */
extern void func_ov000_021bb654(UnkStruct *self, int x, int y);

int func_ov011_02264878(UnkParam *param) {
    UnkStruct *obj = &data_ov011_02279360[param->unk6];
    int x = param->unk0_7 << 12;
    int y = param->unk0_16 << 12;
    int isOne = 0;

    if (param->unk0_3 == 1) {
        isOne = 1;
    }
    if (isOne) {
        y += 0x1000;
    }
    func_ov000_021bb654(obj, x, y);
    return 0;
}
