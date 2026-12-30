typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_GetSlotSpellCounterCount(int player, int slot);

int Ov020_CountSpellCountersOf(int player) {
    int slot;
    int total = 0;

    for (slot = 0; slot <= 10; slot++) {
        if (func_ov020_021ca8b8(player, slot)->unk0 != 0 && func_ov020_021ca8b8(player, slot)->unkC != 0) {
            total += Ov020_GetSlotSpellCounterCount(player, slot);
        }
    }
    return total;
}
