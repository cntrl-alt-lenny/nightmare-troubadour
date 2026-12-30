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

extern Entry *func_ov000_021be924(int index);

void func_ov000_021be8c4(int index) {
    Entry *entry = func_ov000_021be924(index);
    int i;

    entry->unk0_4 = 0;
    entry->unk0_7 = 0;
    entry->unk0_0 = 0;
    for (i = 0; i < 4; i++) {
        entry->unk4[i] = 0;
    }
}
