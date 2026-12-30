typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern void Ov020_ComputeCardStats(int player, int slot, int *stats);

void func_ov020_0224839c(int player, int slot, int *stats) {
    if (Ov020_GetSlot(player, slot)->unkC == 0) {
        Ov020_GetSlot(player, slot)->unkC = 1;
        Ov020_ComputeCardStats(player, slot, stats);
        Ov020_GetSlot(player, slot)->unkC = 0;
    } else {
        Ov020_ComputeCardStats(player, slot, stats);
    }
}
