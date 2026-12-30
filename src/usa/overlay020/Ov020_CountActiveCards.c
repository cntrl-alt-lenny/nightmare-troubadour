extern int func_ov020_021c26c0(int player, int cardId, int exceptSlot);

int Ov020_CountActiveCards(int id) {
    return func_ov020_021c26c0(0, id, -1) +
            func_ov020_021c26c0(1, id, -1);
}
