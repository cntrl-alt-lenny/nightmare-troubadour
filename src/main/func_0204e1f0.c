typedef struct Archive {
    char pad0[0x1c];
    char *unk1c;
} Archive;

extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);

int func_0204e1f0(Archive *archive, const void *src, unsigned int offset, unsigned int size) {
    MI_CpuCopyBytes(src, archive->unk1c + offset, size);
    return 0;
}
