typedef unsigned int u32;

typedef union {
    u32 raw;
    struct {
        u32 id : 13;
        u32 copyLow : 1;
        u32 unk0_14 : 8;
        u32 copyHigh : 7;
        u32 unk0_29 : 3;
    } bits;
} Ov020CardWord;

int func_ov020_021be634(Ov020CardWord *a, Ov020CardWord *b) {
    return a->raw == b->raw;
}
