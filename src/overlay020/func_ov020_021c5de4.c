typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int a, int b);

int func_ov020_021c5de4(int player) {
    return (func_ov020_021ca8b8(player, 0xb)->unk14 >> 1) & 1;
}
