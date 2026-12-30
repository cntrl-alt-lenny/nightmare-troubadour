typedef struct {
    unsigned char pad0[0x84];
    void *unk84;
} SndArc;

void func_020406f0(void *memory, int size, SndArc *arc) {
    arc->unk84 = 0;
}
