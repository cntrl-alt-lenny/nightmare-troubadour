typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int pad14[4];
    int unk24;
} Unk_021c491c;

extern int Card_IsEffectMonster(int id);
extern int Ov020_CountActiveCards(int id);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Card_GetFlipKind(int id);
extern int Ov020_IsCardProhibited(int cardId, int copy);

int func_ov020_021c491c(Unk_021c491c *card) {
    if (Card_IsEffectMonster(card->unk10) != 0) {
        if (card->unk24 != 0) {
            return 0;
        }
        if (Ov020_CountActiveCards(0x166c) != 0) {
            return 0;
        }
        if (card->unk8 != 0 && Ov020_SlotHasEffect(0, 11, 0x12bf) != 0) {
            return 0;
        }
        if (Card_GetFlipKind(card->unk10) == 1 && Ov020_CountActiveCards(0x148e) != 0) {
            return 0;
        }
        if (Ov020_IsCardProhibited(card->unk10, card->unkC) != 0) {
            return 0;
        }
    }
    return 1;
}
