typedef unsigned int u32;

extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);

int func_0200e54c(void *dst, const void *src, int count) {
    MIi_CpuCopyFast(src, dst, count * 0x6c);
    return 1;
}
