typedef unsigned int u32;

/* ARM gives zero for a shift of 32. Guards and 64-bit shifts both enlarge this loop. */
static inline u32 readword(const char *src) {
    u32 shift = ((u32)src & 3) * 8;
    const u32 *p = (const u32 *)((u32)src & ~3);

    return (p[0] >> shift) | (p[1] << (32 - shift));
}

/* One bit for each four-bit pixel that is at least 4. */
static inline u32 threshold(u32 v) {
    v |= (v & 0x77777777) + 0x44444444;
    return (v & 0x88888888) >> 3;
}

/* Spread the low four nibbles over four bytes. */
static inline u32 expand(u32 v) {
    v = ((v & 0xff00) << 8) | (v & 0xff);
    return ((v & 0xf000f0) << 4) | (v & 0xf000f);
}

/* 0xff for each byte that is zero. */
static inline u32 mask(u32 x) {
    x |= (x & 0x7f7f7f7f) + 0x7f7f7f7f;
    x = (x & 0x80808080) >> 7;
    return (x + 0x7f7f7f7f) ^ 0x80808080;
}

void func_0200366c(const char *src, int x, int y, int size, int tilesPerRow, u32 *dst, u32 rowBytes) {
    int row;
    int offset = x & 3;
    int shift = offset * 4;
    int shift8 = offset * 8;

    if (size + offset > 12) {
        for (row = 0; row < size; row++) {
            u32 a = threshold(readword(src));
            u32 b = threshold(readword(src + 4)) & (0xffffffff >> (32 - (size - 8) * 4));
            u32 *out = &dst[(x >> 2) + y * (tilesPerRow * 2)];
            u32 v;
            u32 m;

            y++;
            v = expand(a);
            v <<= shift8;
            m = mask(v);
            out[0] = (~m & 0xe0e0e0e0) | (out[0] & m) | (~m & (v << 4));
            v = expand((b << (shift + 16)) | (a >> (16 - shift)));
            m = mask(v);
            out[1] = (~m & 0xe0e0e0e0) | (out[1] & m) | (~m & (v << 4));
            v = expand((b << shift) | (a >> (32 - shift)));
            m = mask(v);
            out[2] = (~m & 0xe0e0e0e0) | (out[2] & m) | (~m & (v << 4));
            v = expand(b >> (16 - shift));
            m = mask(v);
            out[3] = (~m & 0xe0e0e0e0) | (out[3] & m) | (~m & (v << 4));
            src = (const char *)((u32)src + rowBytes);
        }
    } else {
        for (row = 0; row < size; row++) {
            u32 a = threshold(readword(src));
            u32 b = threshold(readword(src + 4)) & (0xffffffff >> (32 - (size - 8) * 4));
            u32 *out = &dst[(x >> 2) + y * (tilesPerRow * 2)];
            u32 v;
            u32 m;

            y++;
            v = expand(a);
            v <<= shift8;
            m = mask(v);
            out[0] = (~m & 0xe0e0e0e0) | (out[0] & m) | (~m & (v << 4));
            v = expand((b << (shift + 16)) | (a >> (16 - shift)));
            m = mask(v);
            out[1] = (~m & 0xe0e0e0e0) | (out[1] & m) | (~m & (v << 4));
            v = expand((b << shift) | (a >> (32 - shift)));
            m = mask(v);
            out[2] = (~m & 0xe0e0e0e0) | (out[2] & m) | (~m & (v << 4));
            src = (const char *)((u32)src + rowBytes);
        }
    }
}
