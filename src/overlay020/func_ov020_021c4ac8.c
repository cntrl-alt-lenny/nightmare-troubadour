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

int func_ov020_021c4ac8(int player, int cardId) {
    int slot;

    for (slot = 5; slot <= 10; slot++) {
        int id = func_ov020_021ca8b8(player, slot)->unk0;

        if (id > 0 && func_ov020_021ca8b8(player, slot)->unkC != 0 && id == cardId) {
            return slot;
        }
    }
    return -1;
}
