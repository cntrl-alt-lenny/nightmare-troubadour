typedef struct {
    unsigned *unk0;
    unsigned pad4;
    unsigned *unk8;
} Buffer;

int func_ov000_021b7dac(Buffer *buf)
{
    unsigned *src = buf->unk8;
    unsigned *dst = src;
    int count = 0;
    while ((int)src < (int)buf->unk0) {
        dst[0] = src[0] | (src[2] << 8) | (src[4] << 16) | (src[6] << 24);
        dst[1] = src[1];
        dst[2] = src[3];
        dst[3] = src[5];
        dst[4] = src[7];
        src += 8;
        dst += 5;
        count++;
    }
    return count * 20;
}
