typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    void *unk0;
    u8 pad4[0x10];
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

extern void func_ov000_021c1cb0(int picture, int variant, int partOfDay, int effect, char *path);
extern void *func_02006d98(const char *path, int mode);

void func_ov000_021bfc10(void) {
    char path[32];

    func_ov000_021c1cb0(data_ov000_0225cf3c.unk14_12, data_ov000_0225cf3c.unk14_20,
        data_ov000_0225cf3c.unk14_25, 0, path);
    data_ov000_0225cf3c.unk0 = func_02006d98(path, 4);
}
