typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x7cc];
} UnkPlayer;

typedef struct {
    UnkPlayer players[2];
    u32 unkF98;
    u32 unkF9C;
} Unk_0228104c;

extern Unk_0228104c data_ov020_0228104c;

extern int Card_IsMonster(int id);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int func_ov020_021c477c(int player, int cardId, int exceptSlot) {
    int slot;
    int count = 0;

    if (Card_IsMonster(cardId) != 0) {
        for (slot = 0; slot < 5; slot++) {
            int id = func_ov020_021ca8b8(player, slot)->unk0;

            if (id > 0 && slot != exceptSlot && id == cardId) {
                Unk_021ca8b8 *a = func_ov020_021ca8b8(player, slot);
                Unk_021ca8b8 *b = func_ov020_021ca8b8(player, slot);

                if (~((a->unk14 >> 1) & 1) & (b->unkC & ~((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1))) {
                    if ((data_ov020_0228104c.unkF9C & (1 << ((player << 4) + slot))) == 0) {
                        count++;
                    }
                }
            }
        }
    } else {
        for (slot = 5; slot <= 10; slot++) {
            int id = func_ov020_021ca8b8(player, slot)->unk0;

            if (id > 0 && slot != exceptSlot && id == cardId) {
                Unk_021ca8b8 *a = func_ov020_021ca8b8(player, slot);
                Unk_021ca8b8 *b = func_ov020_021ca8b8(player, slot);

                if (~((a->unk14 >> 1) & 1) & (b->unkC & ~((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1))) {
                    count++;
                }
            }
        }
    }
    return count;
}
