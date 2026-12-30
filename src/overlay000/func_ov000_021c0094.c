typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x12c];
    u32 unk12c_0 : 2;
    u32 unk12c_2 : 8;
    u32 unk12c_10 : 8;
    u32 unk12c_18 : 1;
    u32 unk12c_19 : 13;
} Window;

extern Window data_ov000_0225cf5c;

u32 func_ov000_021c0094(void) {
    return data_ov000_0225cf5c.unk12c_18;
}
