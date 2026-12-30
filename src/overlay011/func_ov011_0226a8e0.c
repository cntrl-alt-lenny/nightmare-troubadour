typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 4;
    u32 unk0_4 : 3;
    u32 unk0_7 : 16;
    u32 unk0_23 : 9;
    u8 unk4[4];
    int unk8;
} Entry;

typedef struct {
    u8 pad0[0x2330];
    u32 unk2330_0 : 9;
    u32 unk2330_9 : 4;
    int unk2330_13 : 5;
    int unk2330_18 : 5;
    u32 unk2330_23 : 8;
    u32 unk2330_31 : 1;
} UnkStruct_0227b6c8;

extern UnkStruct_0227b6c8 data_ov011_0227b6c8;
extern u32 func_ov011_02263070(void);
extern Entry *func_ov000_021be924(int index);
extern u32 func_ov000_021bd090(void);
extern void func_ov000_021bce5c(u32 value);
extern void func_ov000_021bcfdc(int id, int arg1, int arg2, int arg3);
extern void func_ov000_021bde20(int mode, int index, int unused);
extern void func_ov000_021bb868(int index);

void func_ov011_0226a8e0(void) {
    UnkStruct_0227b6c8 *ptr = &data_ov011_0227b6c8;
    int index;
    Entry *entry;
    u32 value;
    int i;

    index = func_ov011_02263070() - 1;
    entry = func_ov000_021be924(index);
    value = func_ov000_021bd090();
    if (value != 0) {
        func_ov000_021bce5c(value);
    }
    for (i = 0; i < 4; i++) {
        entry->unk4[i] = 0;
    }
    switch (ptr->unk2330_13) {
    case 2:
        entry->unk0_4 = 1;
        switch (ptr->unk2330_18) {
        case 0:
            func_ov000_021bcfdc(index, 7, -1, 0);
            break;
        case 1:
            func_ov000_021bcfdc(index, 5, ptr->unk2330_23, 0);
            entry->unk0_7 = 1;
            entry->unk4[0] = ptr->unk2330_23 - 1;
            break;
        case 2:
            func_ov000_021bcfdc(index, 6, ptr->unk2330_23, 0);
            entry->unk0_7 = 2;
            entry->unk4[1] = ptr->unk2330_23 - 1;
            break;
        case 3:
            func_ov000_021bcfdc(index, 7, -1, 0);
            func_ov000_021bcfdc(index, 4, ptr->unk2330_23, 1);
            entry->unk0_7 = 4;
            entry->unk4[2] = ptr->unk2330_23 - 1;
            break;
        case 4:
            func_ov000_021bcfdc(index, 7, ptr->unk2330_23 - 1, 0);
            entry->unk0_7 = 8;
            entry->unk4[3] = ptr->unk2330_23 - 1;
            break;
        }
        break;
    case 3:
        func_ov000_021bcfdc(index, 7, 7, 0);
        if (ptr->unk2330_18 == 7) {
            entry->unk0_7 = 0x80;
        } else {
            func_ov000_021bcfdc(index, 9, ptr->unk2330_18, 1);
            entry->unk0_7 = 1 << ptr->unk2330_18;
        }
        entry->unk0_4 = 2;
        break;
    case 4:
        func_ov000_021bcfdc(index, 7, 8, 0);
        if (ptr->unk2330_18 == 7) {
            entry->unk0_7 = 0x80;
        } else {
            func_ov000_021bcfdc(index, 9, ptr->unk2330_18, 1);
            entry->unk0_7 = 1 << ptr->unk2330_18;
        }
        entry->unk0_4 = 3;
        break;
    }
    func_ov000_021bde20(ptr->unk2330_9, func_ov011_02263070() - 1, 0);
    func_ov000_021bb868(func_ov011_02263070() - 1);
    if (ptr->unk2330_13 != 0) {
        entry->unk0_4 = ptr->unk2330_13 - 1;
    } else {
        entry->unk0_4 = 0;
    }
}
