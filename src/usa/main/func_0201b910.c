int func_0201b910(int i) {
    if (i >= 5) {
        return 1 << ((i - 5) % 4);
    } else {
        return 1 << (i % 4);
    }
}
