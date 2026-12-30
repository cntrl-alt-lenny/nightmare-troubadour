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
    u32 unk18_0 : 4;
    u32 unk18_4 : 28;
    u8 unk1c;
} Background;

extern Background data_ov000_0225cf3c;
extern void func_ov000_021beab4(int a, int b, int c);

void func_ov000_021bea84(void) {
    func_ov000_021beab4(data_ov000_0225cf3c.unk14_12, data_ov000_0225cf3c.unk14_20,
        data_ov000_0225cf3c.unk14_25);
}
