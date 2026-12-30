typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x9f4];
    u32 unk9f4_0 : 16;
    u32 unk9f4_16 : 3;
    u32 unk9f4_19 : 6;
    u32 unk9f4_25 : 3;
    u32 unk9f4_28 : 1;
    u32 unk9f4_29 : 1;
    u32 unk9f4_30 : 2;
} Ov011_0227906c;

extern Ov011_0227906c data_ov011_0227906c;

u32 func_ov011_02263058(void) {
    return data_ov011_0227906c.unk9f4_28;
}
