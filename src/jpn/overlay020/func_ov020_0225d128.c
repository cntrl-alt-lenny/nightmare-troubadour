typedef unsigned short u16;
typedef unsigned char u8;

/* Copy two pixels at a time into 8 by 8 tiles, starting four rows down. */
void func_ov020_0225d128(u8 *dst, int x, int width, u8 *src) {
    int y;
    u8 *tileRow;
    int column;

    for (y = 0; y < 8; y++) {
        tileRow = dst + (((y + 4) >> 3) << 8) + (((y + 4) & 7) << 3);
        for (column = 0; column < width; column += 2) {
            *(u16 *)(tileRow + (((x + column) >> 3) << 6) + ((x + column) & 7)) =
                    *(u16 *)(src + y * 8 + column);
        }
    }
}
