typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x14];
    u32 unk14_0 : 4;
    u32 unk14_4 : 8;
    u32 unk14_12 : 8;
    u32 unk14_20 : 5;
    u32 unk14_25 : 5;
    u32 unk14_30 : 2;
    u32 unk18;
    u8 unk1c;
} Background;

extern Background data_ov000_0225cf3c;

void func_ov000_021bff04(int arg0, int arg1, int arg2) {
    Background *background = &data_ov000_0225cf3c;

    if (background->unk14_20 == arg1 && background->unk14_12 == arg0 && background->unk14_25 == arg2) {
        return;
    }
    background->unk14_0 = 1;
    background->unk14_4 = 0;
    background->unk14_12 = (u8)arg0;
    background->unk14_20 = (u8)arg1;
    background->unk14_25 = (u8)arg2;
}
