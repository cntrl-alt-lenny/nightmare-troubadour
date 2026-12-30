extern int func_ov020_021c45c8(int player, int cardId);
extern int Ov020_CountActiveCards(int id);

int func_ov020_021c9d34(int player) {
    if (func_ov020_021c45c8(1 - player, 0x1480) != 0) {
        return 0;
    }
    return Ov020_CountActiveCards(0x159d) == 0;
}
