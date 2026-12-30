extern int func_ov020_021c257c(int player, int cardId, int exceptSlot);

int Ov020_CountActiveCards(int id) {
    return func_ov020_021c257c(0, id, -1) +
            func_ov020_021c257c(1, id, -1);
}
