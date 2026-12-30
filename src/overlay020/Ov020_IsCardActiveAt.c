typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *Ov020_GetSlot(int a, int b);

int Ov020_IsCardActiveAt(int a, int b, u32 c) {
    if (c == Ov020_GetSlot(a, b)->unk0 &&
        Ov020_GetSlot(a, b)->unkC != 0 &&
        !((Ov020_GetSlot(a, b)->unk14 >> 5) & 1) &&
        !((Ov020_GetSlot(a, b)->unk14 >> 1) & 1)) {
        return 1;
    }
    return 0;
}
