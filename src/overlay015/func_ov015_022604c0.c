typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x48c];
    u32 unk48C_0 : 9;
    u32 unk48C_9 : 8;
} Ov015State;

extern Ov015State data_ov015_0226b4a8;

u32 func_ov015_022604c0(void) {
    return data_ov015_0226b4a8.unk48C_9;
}
