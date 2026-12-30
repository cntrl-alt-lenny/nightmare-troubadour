int Card_IsUsableByEitherPlayer(int id) {
    switch (id) {
    case 0x1232:
    case 0x149c:
        return 1;
    }
    return 0;
}
