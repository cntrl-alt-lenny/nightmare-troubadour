typedef unsigned short u16;
typedef unsigned int u32;

unsigned short *G2_GetBG2ScrPtr(void) {
    u32 mode = *(volatile u32 *)0x04000000 & 7;
    u16 v = *(volatile u16 *)0x0400000c;
    int base = ((*(volatile u32 *)0x04000000 & 0x38000000) >> 27) << 16;
    u32 sz = (u32)(v & 0x1f00) >> 8;
    switch (mode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        return (unsigned short *)(base + 0x06000000 + (sz << 11));
    case 5:
        if (v & 0x80) {
            return (unsigned short *)((sz << 14) + 0x06000000);
        } else {
            return (unsigned short *)(base + 0x06000000 + (sz << 11));
        }
    case 6:
        return (unsigned short *)(0x06000000);
    default:
        return 0;
    }
}
