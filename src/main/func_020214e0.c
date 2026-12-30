typedef unsigned int u32;

int func_020214e0(void) {
    u32 mode = (*(volatile u32 *)0x04000000 & 0x1f00) >> 8;

    *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | ((mode & ~1) << 8);
    return 1;
}
