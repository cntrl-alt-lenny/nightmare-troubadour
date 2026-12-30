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

extern Background data_ov000_0225cf3c;
extern void func_ov000_021bea78(int a, int b, int c);

void func_ov000_021bfeb0(int arg0, int arg1, int arg2) {
    func_ov000_021bea78(arg0, arg1, arg2);
    data_ov000_0225cf3c.unk14_12 = (u8)arg0;
    data_ov000_0225cf3c.unk14_20 = (u8)arg1;
}
