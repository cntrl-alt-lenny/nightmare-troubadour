typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x14];
    u32 unk14;
    u32 unk18_0 : 4;
    u32 unk18_4 : 8;
    u32 unk18_12 : 5;
    u32 unk18_17 : 5;
    u32 unk18_22 : 4;
    u32 unk18_26 : 6;
    u8 unk1c;
} Background;

extern Background data_ov000_0225cf3c;

void func_ov000_021bee20(int *variant, int *picture, int *partOfDay, int *effect) {
    *variant = data_ov000_0225cf3c.unk18_4;
    *picture = data_ov000_0225cf3c.unk18_12;
    *partOfDay = data_ov000_0225cf3c.unk18_17;
    *effect = data_ov000_0225cf3c.unk18_22;
}
