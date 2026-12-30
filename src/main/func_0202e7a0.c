typedef struct {
    unsigned char unk0;
    unsigned char unk1;
    char pad2[5];
    unsigned char unk7;
} Unk021ab734;

typedef struct {
    void *unk0;
    char pad4[0x30];
    unsigned int unk34;
} Unk0202e7a0;

extern Unk021ab734 *data_021ab734;
extern short data_021ab700;
extern void func_0202d31c(int a, int b, int c);
extern void func_0202f798(void *p);

void func_0202e7a0(Unk0202e7a0 *p) {
    if ((data_021ab734[p->unk34 & 0xffff].unk1 >> 4) != 0) {
        data_021ab700--;
        if (data_021ab700 <= 0) {
            data_021ab700 = 0;
            func_0202d31c(0, 0x7f, 8);
        }
    }
    func_0202f798(p->unk0);
}
