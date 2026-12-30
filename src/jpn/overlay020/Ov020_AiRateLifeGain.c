extern int func_ov020_021c23c8(int player, int cardId);
extern int Ov020_CountInHand(int player, int cardId);
extern int Ov020_CountInDeck(int player, int cardId);

int Ov020_AiRateLifeGain(int player) {
    if (func_ov020_021c23c8(1 - player, 0x1256) != 0) {
        return 0;
    }
    if (func_ov020_021c23c8(player, 0x144d) != 0) {
        return 2;
    }
    return Ov020_CountInHand(player, 0x144d) + Ov020_CountInDeck(player, 0x144d) <= 0;
}
