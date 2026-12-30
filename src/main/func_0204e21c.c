typedef struct Archive {
    char pad0[0x1c];
    char *unk1c;
} Archive;

extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);

int func_0204e21c(Archive *archive, void *dst, unsigned int offset, unsigned int size) {
    MI_CpuCopyBytes(archive->unk1c + offset, dst, size);
    return 0;
}
