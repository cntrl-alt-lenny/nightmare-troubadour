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

int Ov020_CountSlotMatches(int player, int cardId) {
    int slot;
    int count = 0;

    for (slot = 0; slot <= 10; slot++) {
        if (cardId == func_ov020_021ca8b8(player, slot)->unk0) {
            count++;
        }
    }
    return count;
}
