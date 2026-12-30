typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int func_ov020_0223d2c4(int card);
extern int Ov020_CanSpecialSummon(int player);
extern int func_ov020_021c9d34(int player);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c6c50(int player, int slot);
extern u32 Card_GetAttribute(int id);
extern int func_ov020_021c63d4(int a, int b, int c);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);

int func_ov020_0223d17c(int player, int card) {
    int remaining = func_ov020_0223d2c4(card);
    int useField = Ov020_SlotHasEffect(player, 11, 0x14a0);
    int i;
    int matches;

    if (Ov020_CanSpecialSummon(player) == 0) {
        return 0;
    }
    if (func_ov020_021c9d34(player) == 0) {
        return 0;
    }
    if (Ov020_CountFreeMonsterZones(player) == 0 && useField == 0) {
        return 0;
    }
    if (useField != 0) {
        for (i = 0; i < 5; i++) {
            if (func_ov020_021ca8b8(player, i)->unk0 != 0) {
                if (card == 0x1466) {
                    matches = func_ov020_021c6c50(player, i) == 3;
                } else {
                    matches = func_ov020_021c63d4(player, i, Card_GetAttribute(card));
                }
                if (matches != 0) {
                    if (--remaining == 0) {
                        return 1;
                    }
                }
            }
        }
        return 0;
    }
    return Ov020_CountListableCards(player, card, 0) >= remaining;
}
