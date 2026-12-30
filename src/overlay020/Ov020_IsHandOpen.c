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

int Ov020_IsHandOpen(int player) {
    return (Ov020_GetSlot(player, 0xb)->unk14 >> 1) & 1;
}
