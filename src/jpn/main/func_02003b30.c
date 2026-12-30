typedef unsigned int u32;

/* ARM gives zero for a shift of 32. Guards and 64-bit shifts both enlarge this loop. */
static inline u32 readword(u32 src) {
    u32 shift = (src & 3) * 8;

    src &= ~3;
    return (((const u32 *)src)[0] >> shift) | (((const u32 *)src)[1] << (32 - shift));
}

/* One bit for each four-bit pixel that is 4 or more. */
static inline u32 threshold(u32 x) {
    x |= (x & 0x77777777) + 0x44444444;
    return (x & 0x88888888) >> 3;
}

/* Spread four four-bit pixels over four bytes. */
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

void func_02003b30(const void *glyph, int x, int y, int size, int tilesPerRow, u32 *dst, int rowBytes) {
    u32 src = (u32)glyph;
    int row;
    int offset = x & 3;
    int shift = offset * 4;
    int byteShift = offset * 8;

    if (size + offset > 12) {
        for (row = 0; row < size; row++) {
            u32 a = threshold(readword(src));
            u32 b = threshold(readword(src + 4)) & (0xffffffff >> (32 - (size - 8) * 4));
            u32 *out = &dst[(x >> 2) + y * (tilesPerRow * 2)];
            u32 pixels;
            u32 keep;

            y++;
            pixels = expand(a) << byteShift;
            keep = mask(pixels);
            out[0] = (out[0] & keep) | (pixels & ~keep);
            pixels = expand((b << (shift + 16)) | (a >> (16 - shift)));
            keep = mask(pixels);
            out[1] = (out[1] & keep) | (pixels & ~keep);
            pixels = expand((b << shift) | (a >> (32 - shift)));
            keep = mask(pixels);
            out[2] = (out[2] & keep) | (pixels & ~keep);
            pixels = expand(b >> (16 - shift));
            keep = mask(pixels);
            out[3] = (out[3] & keep) | (pixels & ~keep);
            src += rowBytes;
        }
    } else {
        for (row = 0; row < size; row++) {
            u32 a = threshold(readword(src));
            u32 b = threshold(readword(src + 4)) & (0xffffffff >> (32 - (size - 8) * 4));
            u32 *out = &dst[(x >> 2) + y * (tilesPerRow * 2)];
            u32 pixels;
            u32 keep;

            y++;
            pixels = expand(a) << byteShift;
            keep = mask(pixels);
            out[0] = (out[0] & keep) | (pixels & ~keep);
            pixels = expand((b << (shift + 16)) | (a >> (16 - shift)));
            keep = mask(pixels);
            out[1] = (out[1] & keep) | (pixels & ~keep);
            pixels = expand((b << shift) | (a >> (32 - shift)));
            keep = mask(pixels);
            out[2] = (out[2] & keep) | (pixels & ~keep);
            src += rowBytes;
        }
    }
}
