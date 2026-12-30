typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021c73f0(int player, int slot, int *stats);

static inline int max(int a, int b) {
    return a > b ? a : b;
}

void func_ov020_022452a8(int player, int *attack, int *defence, int faceUpOnly) {
    int stats[7];
    int slot;

    *attack = *defence = 0;
    for (slot = 0; slot < 5; slot++) {
        if (func_ov020_021ca8b8(player, slot)->unk0 != 0) {
            if (func_ov020_021ca8b8(player, slot)->unkC != 0) {
                func_ov020_021c73f0(player, slot, stats);
            } else if (faceUpOnly == 0) {
                func_ov020_021ca8b8(player, slot)->unkC = 1;
                func_ov020_021c73f0(player, slot, stats);
                func_ov020_021ca8b8(player, slot)->unkC = 0;
            } else {
                continue;
            }
            *attack = max(*attack, stats[4]);
            *defence = max(*defence, stats[5]);
        }
    }
}
