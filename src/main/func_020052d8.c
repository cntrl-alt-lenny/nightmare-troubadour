#include "game/glyph_tiles.h"
/* ARM gives zero for a shift of 32. Guards and 64-bit shifts both enlarge this loop. */
static inline u32 readword(const u8 *src) {
    u32 shift = ((u32)src & 3) * 8;
    const u32 *p = (const u32 *)((u32)src & ~3);

    return (p[0] >> shift) | (p[1] << (32 - shift));
}

static inline u32 pixels(u32 x) {
    x |= (x & 0x77777777) + 0x44444444;
    return (x & 0x88888888) >> 3;
}

static inline u32 mask(u32 x) {
    x |= (x & 0x77777777) + 0x77777777;
    x = (x & 0x88888888) >> 3;
    return (x + 0x77777777) ^ 0x88888888;
}

/* Threshold each four-bit pixel to make the shadow mask. */
/* Indexing adjacent tiles separately changes the loop. The row offsets span whole tiles. */
void func_020052d8(const u8 *src, int x, int y, int size, int tilesPerRow,
        GlyphTile4 *dst, u32 rowBytes) {
    int row;
    int offset = x & 7;
    int shift = offset * 4;
    u32 a;
    u32 b;
    u32 *out;
    u32 left;
    u32 middle;
    u32 right;

    if (size + offset > 16) {
        for (row = 0; row < size; row++) {
            a = pixels(readword(src));
            b = pixels(readword(src + 4)) & (0xffffffffU >> (32 - (size - 8) * 4));
            out = &dst[tilesPerRow * (y >> 3) + (x >> 3)].rows[y & 7];
            left = a << shift;
            out[0] = left | (out[0] & mask(left));
            middle = (a >> (32 - shift)) | (b << shift);
            out[8] = middle | (out[8] & mask(middle));
            right = b >> (32 - shift);
            out[16] = right | (out[16] & mask(right));
            src = (const u8 *)((u32)src + rowBytes);
            y++;
        }
    } else {
        for (row = 0; row < size; row++) {
            a = pixels(readword(src));
            b = pixels(readword(src + 4)) & (0xffffffffU >> (32 - (size - 8) * 4));
            out = &dst[tilesPerRow * (y >> 3) + (x >> 3)].rows[y & 7];
            left = a << shift;
            out[0] = left | (out[0] & mask(left));
            middle = (a >> (32 - shift)) | (b << shift);
            out[8] = middle | (out[8] & mask(middle));
            src = (const u8 *)((u32)src + rowBytes);
            y++;
        }
    }
}
