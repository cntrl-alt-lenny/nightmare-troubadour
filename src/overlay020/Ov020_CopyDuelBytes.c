extern void *memcpy(void *dst, const void *src, unsigned int size);

void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size) {
    memcpy(dst, src, size);
}
