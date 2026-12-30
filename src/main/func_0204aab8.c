void func_0204aab8(unsigned short value, void *dst, int size) {
    int i = 0;

    while (1) {
        if (i < size) {
            *(unsigned short *)((unsigned int)dst + i) = value;
            i += 2;
        } else {
            return;
        }
    }
}
