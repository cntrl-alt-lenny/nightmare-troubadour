typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x11c];
    char *unk11c;
    char *unk120;
    u8 pad124[8];
    u32 unk12c_0 : 2;
    u32 unk12c_2 : 8;
    u32 phase : 8;
    u32 unk12c_18 : 2;
    u32 waitsForKey : 1;
    u32 choice : 4;
    u32 unk12c_25 : 7;
    u8 unk130;
    u8 unk131;
} Story;

extern Story data_ov000_0225cf5c;

void func_ov000_021c09bc(u32 arg0, char *arg1, char *arg2) {
    data_ov000_0225cf5c.unk131 = 1;
    data_ov000_0225cf5c.unk12c_0 = arg0;
    data_ov000_0225cf5c.unk11c = arg1;
    data_ov000_0225cf5c.unk120 = arg2;
    data_ov000_0225cf5c.choice = 0;
}
