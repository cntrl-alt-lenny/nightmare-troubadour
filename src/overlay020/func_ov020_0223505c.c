typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9e8];
    u32 unk9E8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern int Ov020_CountActiveCards(int id);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c6c60(int player, int slot);
extern int func_ov020_021c45c8(int player, int cardId);
extern void Ov020_QueueShowActiveCardEffects(int player, int cardId);
extern unsigned int Ov020_DestroySlotsBySourceCardId(int player, int sourceCardId, int mask);

int func_ov020_0223505c(int turnPlayer) {
    int player;
    int slot;
    int mask;

    if (data_ov020_0228204c.unk9E8 != 0) {
        return 1;
    }
    if (Ov020_CountActiveCards(0x13f8) != 0) {
        mask = 0;
        for (player = 0; player < 2; player++) {
            for (slot = 0; slot < 5; slot++) {
                if (func_ov020_021ca8b8(player, slot)->id != 0 && func_ov020_021ca8b8(player, slot)->unkC != 0
                        && func_ov020_021c6c60(player, slot) <= 3
                        && ((func_ov020_021ca8b8(player, slot)->unk14 >> 16) & 1)) {
                    mask |= 1 << (slot + player * 16);
                }
            }
        }
        if (mask != 0) {
            int source = 1 - turnPlayer;

            if (func_ov020_021c45c8(source, 0x13f8) == 0) {
                source = turnPlayer;
            }
            Ov020_QueueShowActiveCardEffects(-1, 0x13f8);
            Ov020_DestroySlotsBySourceCardId(source, 0x13f8, mask);
            data_ov020_0228204c.unk9E8++;
            return 0;
        }
    }
    return 1;
}
