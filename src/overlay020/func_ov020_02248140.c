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
extern int func_ov020_021c1980(int player, int slot, int mode);
extern void func_ov020_02248210(int player, int slot, int *stats);

int func_ov020_02248140(int player, int skipSlot) {
    int stats[7];
    int slot;
    int best = -1;

    for (slot = 0; slot <= 4; slot++) {
        if (slot == skipSlot) {
            continue;
        }
        if (func_ov020_021ca8b8(player, slot)->unk0 == 0) {
            continue;
        }
        if (func_ov020_021c1980(player, slot, 1) == 0) {
            continue;
        }
        func_ov020_02248210(player, slot, stats);
        if (stats[4] > best) {
            best = stats[4];
        }
    }
    return best;
}
