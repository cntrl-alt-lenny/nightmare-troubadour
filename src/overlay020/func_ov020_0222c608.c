extern int Ov020_CountListableCards(int player, int card, int filter);

int func_ov020_0222c608(int player, int area) {
    return Ov020_CountListableCards(player, 0xfffe, area) != 0 ? 8 : 0;
}
