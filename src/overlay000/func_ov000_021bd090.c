typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x678];
    int unk678;
    u8 pad67C[0x5c];
    u32 unk6D8_0 : 1;
    u32 unk6D8_1 : 1;
    u32 unk6D8_2 : 1;
} Ov000State;

extern Ov000State data_ov000_0225c858;

u32 func_ov000_021bd090(void) {
    return data_ov000_0225c858.unk6D8_0;
}
