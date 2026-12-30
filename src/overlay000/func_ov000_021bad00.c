typedef unsigned int u32;

extern void func_02045050(const void *src);

void func_ov000_021bad00(u32 *src) {
    u32 key[8];
    int i;

    for (i = 0; i < 8; i++) {
        key[i] = src[i * 4] | (src[i * 4 + 1] << 8) | (src[i * 4 + 2] << 16) | (src[i * 4 + 3] << 24);
    }
    func_02045050(key);
}
