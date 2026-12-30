typedef struct {
    unsigned char pad0[0x88];
    void *unk88;
} SndArc;

void func_02040708(void *memory, int size, SndArc *arc) {
    arc->unk88 = 0;
}
