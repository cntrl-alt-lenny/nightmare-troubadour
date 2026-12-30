typedef unsigned int u32;

/* ARM gives zero for a shift of 32. Guards and 64-bit shifts both enlarge this loop. */
static inline u32 readword(const void *src) {
    u32 a = (u32)src;
    u32 shift = (a & 3) * 8;
    const u32 *p = (const u32 *)(a & ~3);

    return (p[0] >> shift) | (p[1] << (32 - shift));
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

static inline u32 blend(u32 old, u32 v) {
    u32 keep = mask(v);

    return (v & ~keep) | ((old & keep) | ((((v >> 1) & 0x0f0f0f0f) << 5) & ~keep));
}

void func_0200453c(const char *src, int x, int y, int size, int width, u32 *dst, u32 rowBytes) {
    int row;
    int offset = x & 3;
    int shift = offset * 4;
    int shift8 = offset * 8;

    if (size + offset > 12) {
        for (row = 0; row < size; row++) {
            u32 lo = readword(src);
            u32 hi = readword(src + 4) & (0xffffffff >> (32 - (size - 8) * 4));
            u32 *out = &dst[(x >> 2) + y * (width * 2)];

            y++;
            out[0] = blend(out[0], expand(lo) << shift8);
            out[1] = blend(out[1], expand((hi << (shift + 16)) | (lo >> (16 - shift))));
            out[2] = blend(out[2], expand((hi << shift) | (lo >> (32 - shift))));
            out[3] = blend(out[3], expand(hi >> (16 - shift)));
            src = (const char *)((u32)src + rowBytes);
        }
    } else {
        for (row = 0; row < size; row++) {
            u32 lo = readword(src);
            u32 hi = readword(src + 4) & (0xffffffff >> (32 - (size - 8) * 4));
            u32 *out = &dst[(x >> 2) + y * (width * 2)];

            y++;
            out[0] = blend(out[0], expand(lo) << shift8);
            out[1] = blend(out[1], expand((hi << (shift + 16)) | (lo >> (16 - shift))));
            out[2] = blend(out[2], expand((hi << shift) | (lo >> (32 - shift))));
            src = (const char *)((u32)src + rowBytes);
        }
    }
}
