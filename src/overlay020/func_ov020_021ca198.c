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

void func_ov020_021ca198(int player, int slot, int bit, int enabled) {
    if (enabled != 0) {
        Ov020_GetSlot(player, slot)->unk14 |= 1u << bit;
    } else {
        Ov020_GetSlot(player, slot)->unk14 &= ~(1u << bit);
    }
}
