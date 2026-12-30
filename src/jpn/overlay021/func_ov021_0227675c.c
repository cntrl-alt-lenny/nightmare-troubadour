#include <nitro/gx_load.h>

typedef unsigned int u32;

extern void func_020484c8(const void *start, u32 size);

void func_ov021_0227675c(char *src, int offset) {
    int i;
    int top;

    func_020484c8(src, 0x400);
    top = offset;
    for (i = 0; i < 4; i++) {
        GX_LoadOBJ(src, top, 0x80);
        GX_LoadOBJ(src + 0x200, offset + (i * 2 + 1) * 0x80, 0x80);
        GXS_LoadOBJ(src, top, 0x80);
        GXS_LoadOBJ(src + 0x200, offset + (i * 2 + 1) * 0x80, 0x80);
        top += 0x100;
        src += 0x80;
    }
}
