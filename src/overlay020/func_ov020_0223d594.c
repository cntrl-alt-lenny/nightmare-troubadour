typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x14];
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_CountActiveCards(int id);
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);

int func_ov020_0223d594(int player) {
    int slot;
    int count = 0;
    int opponent;

    if ((func_ov020_021ca8b8(player, 0xb)->unk14 >> 17) & 1) {
        return count;
    }
    if (Ov020_SlotHasEffect(player, 0xb, 0x12f3) != 0) {
        return count;
    }
    if (Ov020_CountActiveCards(0x13f2) > 0) {
        return count;
    }
    opponent = 1 - player;
    for (slot = count; slot <= 4; slot++) {
        if (Ov020_CanTribute(opponent, opponent, slot) != 0) {
            count++;
        }
    }
    return count >= 2;
}
