typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u32 func_0204a3e4(const u8 *begin, const u8 *pos, u32 left, u16 *outDistance);

u32 func_0204a4f0(const u8 *src, u32 size, u8 *dst) {
    const u8 *start = src;
    u32 count = 4;
    u16 offset;
    u8 flags;
    u8 i;
    u32 limit = size;
    u8 *flagptr;
    u32 length;

    *(u32 *)dst = (size << 8) | 0x10;
    dst += 4;
    while (size != 0) {
        flags = 0;
        flagptr = dst++;
        count++;
        for (i = 0; i < 8; i++) {
            flags <<= 1;
            if (size != 0) {
                length = func_0204a3e4(start, src, size, &offset);
                if (length != 0) {
                    flags |= 1;
                    count += 2;
                    if (count >= limit) {
                        return 0;
                    }
                    *dst++ = ((length - 3) << 4) | ((offset - 1) >> 8);
                    *dst++ = offset - 1;
                    src += length;
                    size -= length;
                } else {
                    *dst++ = *src++;
                    size--;
                    count++;
                    if (count >= limit) {
                        return 0;
                    }
                }
            }
        }
        *flagptr = flags;
    }
    i = 0;
    while ((count + i) & 3) {
        *dst++ = 0;
        i++;
    }
    return count;
}
