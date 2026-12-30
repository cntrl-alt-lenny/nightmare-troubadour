typedef struct G3dTex G3dTex;

typedef struct {
    G3dTex *unk0;
    void *unk4;
    void *unk8;
} Unk021b92ac;

extern int func_ov000_021b9358(Unk021b92ac *arg0, int *texKey, int *tex4x4Key, int *plttKey);
extern void NNS_G3dTexSetTexKey(G3dTex *tex, int texKey, int tex4x4Key);
extern void NNS_G3dPlttSetPlttKey(void *tex, int key);
extern int func_ov000_021ba7b4(void (*callback)(void *), void *arg);
extern int func_ov000_021b95fc(struct G3dTex *tex);
extern int func_ov000_021b95d8(struct G3dTex *tex);
extern int func_ov000_021b952c(Unk021b92ac *arg0);

int func_ov000_021b92ac(Unk021b92ac *arg0)
{
    int texKey;
    int tex4x4Key;
    int plttKey;
    G3dTex *tex;

    if (func_ov000_021b9358(arg0, &texKey, &tex4x4Key, &plttKey) == 0)
        return 0;
    tex = arg0->unk0;
    if (tex4x4Key != 0 || texKey != 0) {
        NNS_G3dTexSetTexKey(tex, texKey, tex4x4Key);
        func_ov000_021ba7b4((void (*)(void *))func_ov000_021b95fc, tex);
    }
    if (plttKey != 0) {
        NNS_G3dPlttSetPlttKey(tex, plttKey);
        func_ov000_021ba7b4((void (*)(void *))func_ov000_021b95d8, tex);
    }
    func_ov000_021ba7b4((void (*)(void *))func_ov000_021b952c, arg0);
    return 1;
}
