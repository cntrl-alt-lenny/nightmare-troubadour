typedef unsigned int u32;

typedef struct {
    void *unk0;
    void *unk4;
} Ov000Texture;

typedef struct {
    char pad0[0x2c];
    char *unk2c;
} HeapInfo;

extern HeapInfo data_02096f64;
extern int (*gGfdFreeTexVramFunc)(u32 key);
extern int (*gGfdFreePlttVram)(u32 key);
extern void func_02037008(void *tex, u32 *texKey, u32 *tex4x4Key);
extern u32 func_02036f68(void *tex);
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(char *o, int p);

static inline void FreeBlock(void *block) {
    func_02007320(block);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, (int)block);
}

int func_ov000_021b90cc(Ov000Texture *texture) {
    u32 texKey;
    u32 tex4x4Key;
    u32 plttKey;
    void *tex = texture->unk0;

    func_02037008(tex, &texKey, &tex4x4Key);
    plttKey = func_02036f68(tex);
    if (plttKey != 0) {
        gGfdFreePlttVram(plttKey);
    }
    if (tex4x4Key != 0) {
        gGfdFreeTexVramFunc(tex4x4Key);
    }
    if (texKey != 0) {
        gGfdFreeTexVramFunc(texKey);
    }
    if (texture->unk4 != 0) {
        FreeBlock(texture->unk4);
        texture->unk4 = 0;
    }
    FreeBlock(texture->unk0);
    FreeBlock(texture);
    return 1;
}
