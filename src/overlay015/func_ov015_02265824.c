typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x68];
    u32 unk68_0 : 11;
    u32 unk68_11 : 8;
    u32 unk68_19 : 8;
    u32 unk68_27 : 5;
} UnkStruct;

extern UnkStruct data_ov015_0226b9c4;

void func_ov015_02265824(void) {
    data_ov015_0226b9c4.unk68_11 = 2;
    data_ov015_0226b9c4.unk68_19 = 0;
}
