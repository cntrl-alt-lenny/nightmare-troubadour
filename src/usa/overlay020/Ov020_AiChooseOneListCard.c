extern int Ov020_CountListableCards(int player, int card, int filter);
extern int func_ov020_02243388(int player, int card, int filter);
extern void Ov020_SetChosenListIndex(int index);

int Ov020_AiChooseOneListCard(int player, int card, int filter) {
    int index;

    if (Ov020_CountListableCards(player, card, filter) == 0) {
        return -1;
    }
    index = func_ov020_02243388(player, card, filter);
    if (index < 0) {
        return -1;
    }
    Ov020_SetChosenListIndex(index);
    return index;
}
