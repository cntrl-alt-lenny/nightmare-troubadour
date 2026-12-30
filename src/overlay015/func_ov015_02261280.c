typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x48c];
    u32 unk48C_0 : 25;
    u32 unk48C_25 : 1;
} Ov000State;

extern Ov000State data_ov015_0226b4a8;

int func_ov015_02261280(void) {
    return data_ov015_0226b4a8.unk48C_25;
}
