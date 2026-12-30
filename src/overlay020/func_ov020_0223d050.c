typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int Ov020_CanSpecialSummon(int player);
extern int func_ov020_021c9d34(int player);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c6474(int player, int slot);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);

int func_ov020_0223d050(int player, int card) {
    int i;
    int hasLight;
    int hasDark;
    int count;
    int result;

    if (Ov020_CanSpecialSummon(player) == 0) {
        return 0;
    }
    if (func_ov020_021c9d34(player) == 0) {
        return 0;
    }
    if (Ov020_SlotHasEffect(player, 11, 0x14a0) != 0) {
        hasLight = 0;
        hasDark = 0;
        for (i = 0; i < 5; i++) {
            if (func_ov020_021ca8b8(player, i)->unk0 != 0) {
                switch (func_ov020_021c6474(player, i)) {
                case 1:
                    hasLight = 1;
                    break;
                case 2:
                    hasDark = 1;
                    break;
                }
            }
        }
        if (hasLight != 0 && hasDark != 0) {
            return 1;
        }
        return 0;
    }
    if (Ov020_CountFreeMonsterZones(player) == 0) {
        return 0;
    }
    result = 0;
    count = Ov020_CountListableCards(player, card, 0);
    if (count > 0 && Ov020_CountListableCards(player, card, 1) > 0) {
        result = 1;
    }
    return result;
}
