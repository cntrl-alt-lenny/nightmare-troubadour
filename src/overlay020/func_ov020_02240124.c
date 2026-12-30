typedef unsigned char u8;

typedef struct {
    u8 pad0[0xa0c];
    int unka0c;
    u8 pada10[8];
    int unka18;
    u8 pada1c[0x10];
    int unka2c;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern void func_ov020_0224016c(int player, int copy, int choice, int option);

int func_ov020_02240124(int choice, int special, int option) {
    func_ov020_0224016c(data_ov020_0228204c.unka2c, data_ov020_0228204c.unka0c,
            special ? 2 : choice, option);
    data_ov020_0228204c.unka18 = 0;
    return 1;
}
