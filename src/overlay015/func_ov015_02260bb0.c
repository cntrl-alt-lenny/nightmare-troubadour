typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x49c];
    u32 unk49C_0 : 8;
    u32 unk49C_8 : 4;
    u32 unk49C_12 : 1;
} Ov015State;

extern Ov015State data_ov015_0226b4a8;

void func_ov015_02260bb0(u32 value) {
    data_ov015_0226b4a8.unk49C_8 = value;
}
