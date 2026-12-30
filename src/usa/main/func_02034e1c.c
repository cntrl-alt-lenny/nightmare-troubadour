typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x2c];
    u32 plttKey;
    u16 plttSize;
    u16 plttFlags;
} G3dTex;

u32 func_02034e1c(G3dTex *tex) {
    u32 key;

    tex->plttFlags &= ~1;
    key = tex->plttKey;
    tex->plttKey = 0;
    return key;
}
