typedef struct {
    char pad0[0xa18];
    int unkA18;
    char padA1C[0x10];
    int unkA2C;
    int unkA30;
    int unkA34;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

extern void func_ov020_0224124c(int player, int slot);

void func_ov020_0222d59c(void) {
    func_ov020_0224124c(data_ov020_0228204c.unkA2C, data_ov020_0228204c.unkA30 + data_ov020_0228204c.unkA34);
    data_ov020_0228204c.unkA18 = 0;
}
