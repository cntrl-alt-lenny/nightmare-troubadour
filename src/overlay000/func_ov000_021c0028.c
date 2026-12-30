typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x9c];
    int unk9c;
    u8 pada0[0x8c];
    u32 unk12c_0 : 2;
    u32 unk12c_2 : 8;
    u32 unk12c_10 : 22;
} Story;

extern Story data_ov000_0225cf5c;
extern void func_ov000_021c0f28(void);
extern void func_ov000_021c0edc(void);
extern void func_ov000_021c10fc(u32 open);

void func_ov000_021c0028(void) {
    data_ov000_0225cf5c.unk12c_2 = 3;
    func_ov000_021c0f28();
    func_ov000_021c0edc();
    data_ov000_0225cf5c.unk9c = 0;
    func_ov000_021c10fc(0);
}
