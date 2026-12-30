typedef unsigned short u16;
typedef unsigned int u32;

extern int Ov020_CountInDeck(int player, int cardId);
extern int Ov020_CountInHand(int player, int cardId);
extern int Ov020_CountInGraveByExactId(int side, u32 id);
extern int Ov020_CountSlotMatches(int player, int cardId);

int func_ov020_02244818(int player, int cardId) {
    if (Ov020_CountInDeck(player, (u16)cardId)) {
        return 1;
    }
    /* The lookup takes the low half of the card ID after promotion to a word. */
    if (Ov020_CountInHand(player, (u16)(u32)cardId)) {
        return 1;
    }
    if (Ov020_CountInGraveByExactId(player, (u16)cardId)) {
        return 1;
    }
    return Ov020_CountSlotMatches(player, cardId) != 0;
}
