typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x14];
    u32 unk14_0 : 4;
    u32 unk14_4 : 8;
    u32 unk14_12 : 20;
    u32 unk18_0 : 4;
    u32 unk18_4 : 28;
    u8 unk1c;
} Background;

extern Background data_ov000_0225cf3c;

int func_ov000_021bfff4(void) {
    Background *background = &data_ov000_0225cf3c;

    return background->unk14_0 != 0 || background->unk1c != 0;
}
