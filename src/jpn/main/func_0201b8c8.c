int func_0201b8c8(int i) {
    if (i >= 5) {
        return 1 << ((i - 5) % 4);
    } else {
        return 1 << (i % 4);
    }
}
