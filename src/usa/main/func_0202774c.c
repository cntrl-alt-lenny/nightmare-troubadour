extern int func_020277b0(int id);

int func_0202774c(int password) {
    int card = 0xfa6;

    if (password == 0) {
        return -1;
    }
    do {
        if (password == func_020277b0(card)) {
            return card;
        }
        card++;
    } while (card < 0x18df);
    return -1;
}
