typedef struct {
    unsigned char pad0[0x80];
    void *unk80;
} SndArc;

void func_020406fc(void *memory, int size, SndArc *arc) {
    arc->unk80 = 0;
}
