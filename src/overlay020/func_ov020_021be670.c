typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

void func_ov020_021be670(Ov020CardWord *dst, const Ov020CardWord *src) {
    *dst = *src;
}
