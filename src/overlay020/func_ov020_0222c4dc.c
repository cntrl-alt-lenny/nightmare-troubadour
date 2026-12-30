typedef unsigned char u8;

typedef struct {
    u8 pad0[0xa18];
    int unka18;
    u8 pada1c[4];
    int unka20;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

int func_ov020_0222c4dc(void) {
    if (data_ov020_0228204c.unka18 != 0 && data_ov020_0228204c.unka20 == 0xb) {
        return 1;
    }
    return 0;
}
