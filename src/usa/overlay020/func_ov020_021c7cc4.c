extern int func_0202a99c(int card);
extern int Card_IsSpecialSummonOnly(int card);
extern int Card_IsToon(int id);
extern int Ov020_HasFaceUpToonWorld(int arg);

int func_ov020_021c7cc4(int player, int cardId) {
    if (func_0202a99c(cardId) == 0) {
        return 0;
    }
    if (Card_IsSpecialSummonOnly(cardId) != 0) {
        if (Card_IsToon(cardId) != 0 && Ov020_HasFaceUpToonWorld(player) != 0) {
            return 1;
        }
        return 0;
    }
    return 1;
}
