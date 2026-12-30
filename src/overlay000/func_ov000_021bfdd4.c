typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x14];
    u32 unk14_0 : 4;
    u32 unk14_4 : 8;
    u32 unk14_12 : 8;
    u32 unk14_20 : 5;
    u32 unk14_25 : 7;
    u32 unk18;
    u8 unk1c;
} Background;

typedef struct {
    u8 unk0;
    u8 unk1;
} Picture;

extern Background data_ov000_0225cf3c;
extern const Picture data_ov000_021c7c14[];

int func_ov000_021bfdd4(void) {
    Background *background = &data_ov000_0225cf3c;
    int i = 1;

    while (background->unk14_12 != data_ov000_021c7c14[i].unk0 ||
           background->unk14_20 != data_ov000_021c7c14[i].unk1) {
        i++;
    }
    return i;
}
