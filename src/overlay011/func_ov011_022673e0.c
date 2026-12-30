typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xd74];
    u32 unkd74_0 : 1;
    u32 unkd74_1 : 4;
    u32 unkd74_5 : 4;
    int unkd74_9 : 8;
    u32 unkd74_17 : 15;
} UnkStruct_0227c6c8;

typedef struct {
    u8 pad0[0x1d74];
    u32 unk1d74_0 : 1;
    u32 unk1d74_1 : 4;
    u32 unk1d74_5 : 4;
    int unk1d74_9 : 8;
    u32 unk1d74_17 : 15;
    u8 pad1d78[0x5b8];
    u32 unk2330_0 : 8;
    u32 unk2330_8 : 1;
    u32 unk2330_9 : 4;
    u32 unk2330_13 : 5;
    u32 unk2330_18 : 5;
    u32 unk2330_23 : 8;
    u32 unk2330_31 : 1;
} UnkStruct_0227b6c8;

extern UnkStruct_0227c6c8 data_ov011_0227c6c8;
extern UnkStruct_0227b6c8 data_ov011_0227b6c8;
/* Its definition is written as void, but the result in r0 is used here. */
extern int func_ov011_02268128(void);
extern void func_ov011_02267510(void);
extern void func_ov011_02268bd0(void);

void func_ov011_022673e0(void) {
    UnkStruct_0227b6c8 *ptr = &data_ov011_0227b6c8;
    u32 row = data_ov011_0227c6c8.unkd74_1;
    u32 column = data_ov011_0227c6c8.unkd74_5;

    if (row == 1) {
        if (func_ov011_02268128() != 0) {
            ptr->unk2330_9 = func_ov011_02268128();
        }
        func_ov011_02268bd0();
        return;
    }
    ptr->unk2330_13 = row;
    ptr->unk2330_18 = func_ov011_02268128();
    ptr->unk2330_23 = 0;
    if (row == 2 && column != 0) {
        ptr->unk2330_0 = 6;
        ptr->unk1d74_9 = 0;
        func_ov011_02267510();
    }
    func_ov011_02268bd0();
}
