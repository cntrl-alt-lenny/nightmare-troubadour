typedef unsigned char u8;
typedef unsigned short u16;

extern int sprintf(char *dst, const char *fmt, ...);

void func_02000c64(int value, const char *fmt, void *dst, int asText) {
    int i = 0;
    u8 buf[20];
    u16 *out = dst;

    if (asText != 0) {
        sprintf(dst, fmt, value);
        return;
    }
    sprintf((char *)buf, fmt, value);
    while (buf[i] != 0) {
        out[i] = ((buf[i] + 0x1f) << 8) | 0x82;
        i++;
    }
    out[i] = 0;
}
