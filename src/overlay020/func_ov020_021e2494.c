typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_IsGravekeeper(int id);
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);

int func_ov020_021e2494(Ov020Effect *effect, int player, int slot) {
    int cardId = func_ov020_021ca8b8(player, slot)->unk0;

    if (slot > 4) {
        return 0;
    }
    if (Card_IsGravekeeper(cardId) == 0) {
        return 0;
    }
    if (cardId == 0x158c) {
        return 0;
    }
    if (Ov020_CanTribute(effect->player, player, slot) != 0) {
        if (effect->player == player || func_ov020_021ca8b8(player, slot)->unkC != 0) {
            return 1;
        }
    }
    return 0;
}
