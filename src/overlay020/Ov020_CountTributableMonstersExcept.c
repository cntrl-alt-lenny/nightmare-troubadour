typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int Ov020_CountActiveCards(int id);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);

int Ov020_CountTributableMonstersExcept(int tributingPlayer, int exceptPosition) {
    int player;
    int slot;
    int count = 0;

    if (Ov020_CountActiveCards(0x13f2) > 0) {
        return count;
    }
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot < 5; slot++) {
            if (func_ov020_021ca8b8(player, slot)->unk0 != 0 &&
                    exceptPosition != (u16)((u8)player | ((u8)slot << 8))) {
                count += Ov020_CanTribute(tributingPlayer, player, slot);
            }
        }
    }
    return count;
}
