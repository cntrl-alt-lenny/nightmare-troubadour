extern int func_02027768(int id);

int func_02027704(int password) {
    int card = 0xfa6;

    if (password == 0) {
        return -1;
    }
    do {
        if (password == func_02027768(card)) {
            return card;
        }
        card++;
    } while (card < 0x18df);
    return -1;
}
