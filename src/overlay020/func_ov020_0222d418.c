typedef struct {
    char pad0[0xa18];
    int unkA18;
    char padA1C[0x10];
    int unkA2C;
    int unkA30;
    int unkA34;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern int func_ov020_021d5aa4(int player, int slot, int toggleFace, int minFlipKind, int e);

void func_ov020_0222d418(int action) {
    switch (action) {
    case 8:
    case 9:
        func_ov020_021d5aa4(data_ov020_0228204c.unkA2C,
                data_ov020_0228204c.unkA30 + data_ov020_0228204c.unkA34, 0, 0, 1);
        break;
    }
    data_ov020_0228204c.unkA18 = 0;
}
