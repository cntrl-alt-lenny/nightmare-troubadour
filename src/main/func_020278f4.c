extern int func_02027958(int id);

int func_020278f4(int password) {
    int card = 0xfa6;

    if (password == 0) {
        return -1;
    }
    do {
        if (password == func_02027958(card)) {
            return card;
        }
        card++;
    } while (card < 0x18df);
    return -1;
}
