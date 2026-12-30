typedef struct {
    char pad0[0xa10];
    int unkA10;
    int padA14[3];
    int unkA20;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

void func_ov020_0222c080(void) {
    data_ov020_0228204c.unkA10 = 0;
    data_ov020_0228204c.unkA20 = 0;
}
