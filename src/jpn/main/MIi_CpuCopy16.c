void MIi_CpuCopy16(const void *src, void *dst, int size) {
    int i = 0;

    while (1) {
        if (i < size) {
            *(unsigned short *)((unsigned int)dst + i) = *(const unsigned short *)((unsigned int)src + i);
            i += 2;
        } else {
            return;
        }
    }
}
