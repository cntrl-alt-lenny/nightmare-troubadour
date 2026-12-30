typedef struct G3dTex G3dTex;

typedef struct {
    G3dTex *unk0;
    void *unk4;
    void *unk8;
} Ov000Texture;

typedef struct {
    char pad0[0x2c];
    char *unk2c;
} HeapInfo;

extern HeapInfo data_02096f64;
extern int func_ov000_021b9358(Ov000Texture *texture, int *texKey, int *tex4x4Key, int *plttKey);
extern void NNS_G3dTexSetTexKey(G3dTex *tex, int texKey, int tex4x4Key);
extern void DC_StoreAll(void);
extern void NNS_G3dTexLoad(G3dTex *tex, int beginAndEnd);
extern void NNS_G3dPlttSetPlttKey(void *tex, int key);
extern void NNS_G3dPlttLoad(G3dTex *tex, int beginAndEnd);
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(char *o, int p);

static inline void FreeBlock(void *block) {
    func_02007320(block);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, (int)block);
}

int func_ov000_021b91b4(Ov000Texture *texture) {
    int texKey;
    int tex4x4Key;
    int plttKey;
    G3dTex *tex;

    if (!func_ov000_021b9358(texture, &texKey, &tex4x4Key, &plttKey)) {
        return 0;
    }
    tex = texture->unk0;
    if (tex4x4Key != 0 || texKey != 0) {
        NNS_G3dTexSetTexKey(tex, texKey, tex4x4Key);
        DC_StoreAll();
        NNS_G3dTexLoad(tex, 1);
    }
    if (plttKey != 0) {
        NNS_G3dPlttSetPlttKey(tex, plttKey);
        DC_StoreAll();
        NNS_G3dPlttLoad(tex, 1);
    }
    if (texture->unk4 != 0) {
        FreeBlock(texture->unk4);
        texture->unk4 = 0;
    }
    if (texture->unk8 != 0) {
        FreeBlock(texture->unk8);
        texture->unk8 = 0;
    }
    return 1;
}
