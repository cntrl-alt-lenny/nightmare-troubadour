void Runtime_FillBytes(void *dst, int value, unsigned int size)
{
    unsigned char *bytes = (unsigned char *)dst;
    unsigned int word = (unsigned char)value;
    unsigned int count;
    unsigned int upper;
    if (size >= 32) {
        count = -(unsigned int)bytes & 3;
        if (count) {
            size -= count;
            do {
                *bytes++ = word;
            } while (--count);
        }
        if (word) {
            upper = word << 24;
            upper |= word << 16;
            upper |= word << 8;
            word |= upper;
        }
        count = size >> 5;
        if (count) {
            do {
                *((unsigned int *)bytes)++ = word;
                *((unsigned int *)bytes)++ = word;
                *((unsigned int *)bytes)++ = word;
                *((unsigned int *)bytes)++ = word;
                *((unsigned int *)bytes)++ = word;
                *((unsigned int *)bytes)++ = word;
                *((unsigned int *)bytes)++ = word;
                *((unsigned int *)bytes)++ = word;
            } while (--count);
        }
        count = (size & 31) >> 2;
        if (count) {
            do {
                *((unsigned int *)bytes)++ = word;
            } while (--count);
        }
        size &= 3;
    }
    if (size) {
        do {
            *bytes++ = word;
        } while (--size);
    }
}
