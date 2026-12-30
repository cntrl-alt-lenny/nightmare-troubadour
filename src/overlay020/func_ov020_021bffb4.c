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
extern int Card_IsToken(int id);

int func_ov020_021bffb4(int player, int slot) {
    int cardId = func_ov020_021ca8b8(player, slot)->unk0;

    if (cardId == 0) {
        return 0;
    }
    if (cardId == 0x16f8) {
        if (~((func_ov020_021ca8b8(player, slot)->unk14 >> 1) & 1) &
            (func_ov020_021ca8b8(player, slot)->unkC &
             ~((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1))) {
            return 0;
        }
    }
    if (Card_IsToken(cardId) != 0) {
        return 0;
    }
    return 1;
}
