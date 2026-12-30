typedef unsigned int u32;

/* ARM gives zero for a shift of 32. Guards and 64-bit shifts both enlarge this loop. */
static inline u32 readword(const void *src) {
    u32 shift = ((u32)src & 3) * 8;
    const u32 *p = (const u32 *)((u32)src & ~3);
    u32 remaining = 32 - shift;
    u32 low = p[0];
    u32 high = p[1];

    return (low >> shift) | (high << remaining);
}

static inline u32 expand(u32 v) {
    v = ((v & 0xff00) << 8) | (v & 0xff);
    return ((v & 0xf000f0) << 4) | (v & 0xf000f);
}

static inline u32 mask(u32 x) {
    x |= (x & 0x7f7f7f7f) + 0x7f7f7f7f;
    x = (x & 0x80808080) >> 7;
    return (x + 0x7f7f7f7f) ^ 0x80808080;
}

static inline void blend(u32 *out, u32 pixels) {
    u32 keep = mask(pixels);

    *out = (*out & keep) | (pixels & ~keep);
}

void func_02004180(const void *glyph, int x, int y, int size, int width, u32 *tiles, int rowBytes) {
    int row;
    u32 src = (u32)glyph;
    int offset = x & 3;
    int shift = offset * 4;
    int pixelShift = offset * 8;

    if (size + offset > 12) {
        for (row = 0; row < size; row++) {
            u32 a = readword((const void *)src);
            u32 b = (0xffffffff >> (32 - (size - 8) * 4)) & readword((const unsigned char *)src + 4);
            u32 *out = &tiles[(x >> 2) + y * (width * 2)];

            y++;
            blend(&out[0], expand(a) << pixelShift);
            blend(&out[1], expand((b << (shift + 16)) | (a >> (16 - shift))));
            blend(&out[2], expand((b << shift) | (a >> (32 - shift))));
            blend(&out[3], expand(b >> (16 - shift)));
            src += rowBytes;
        }
    } else {
        for (row = 0; row < size; row++) {
            u32 a = readword((const void *)src);
            u32 b = (0xffffffff >> (32 - (size - 8) * 4)) & readword((const unsigned char *)src + 4);
            u32 *out = &tiles[(x >> 2) + y * (width * 2)];

            y++;
            blend(&out[0], expand(a) << pixelShift);
            blend(&out[1], expand((b << (shift + 16)) | (a >> (16 - shift))));
            blend(&out[2], expand((b << shift) | (a >> (32 - shift))));
            src += rowBytes;
        }
    }
}
