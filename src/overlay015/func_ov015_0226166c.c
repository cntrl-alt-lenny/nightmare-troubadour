typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x4b8];
    int unk4b8;
    u8 pad67C[0x5c];
    u32 unk6D8_0 : 1;
    u32 unk6D8_1 : 1;
    u32 unk6D8_2 : 1;
} Ov000State;

extern Ov000State data_ov015_0226b4a8;

void func_ov015_0226166c(void) {
    data_ov015_0226b4a8.unk4b8 = 0;
}
