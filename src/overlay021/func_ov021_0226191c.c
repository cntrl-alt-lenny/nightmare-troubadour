typedef unsigned int u32;

extern void DC_FlushRange(const void *start, u32 size);
extern void GX_LoadOBJ(void *src, int off, u32 len);
extern void GXS_LoadOBJ(void *src, int off, u32 len);

void func_ov021_0226191c(char *src, int offset) {
    int i;
    int top;

    DC_FlushRange(src, 0x400);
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
