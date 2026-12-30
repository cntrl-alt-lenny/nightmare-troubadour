int func_0201bac4(int i) {
    if (i >= 5) {
        return 1 << ((i - 5) % 4);
    } else {
        return 1 << (i % 4);
    }
}
