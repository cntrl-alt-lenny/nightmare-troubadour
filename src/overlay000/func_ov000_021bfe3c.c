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
extern u8 data_ov000_021c7c14[][2];
extern u8 data_ov000_021c7c15[][2];
/* Defined without parameters, but it hands r0-r2 on to func_ov000_021beab4. */
extern void func_ov000_021bea78(int a, int b, int c);

void func_ov000_021bfe3c(int index, int arg1) {
    data_ov000_0225cf3c.unk14_0 = 0;
    func_ov000_021bea78(index + 0x64, 0, arg1);
    data_ov000_0225cf3c.unk14_12 = data_ov000_021c7c14[index][0];
    data_ov000_0225cf3c.unk14_20 = data_ov000_021c7c15[index][0];
}
