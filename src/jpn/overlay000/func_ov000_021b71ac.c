#include "../game/library_objects.h"

typedef unsigned int u32;

extern u32 (*gNNS_GfdTexVramAllocFunc)(u32 size, u32 mode, int unused);
extern u32 (*gGfdPlttVramAlloc)(u32 size, int flag, int direction);
extern int (*gGfdFreeTexVramFunc)(u32 key);
extern int (*gGfdFreePlttVram)(u32 key);
extern int NNS_G3dTexGetRequiredSize(const unsigned short *tex);
extern int NNS_G3dTex4x4GetRequiredSize(const unsigned short *tex);
extern int NNS_G3dPlttGetRequiredSize(G3dTex *tex);
extern int func_ov000_021b7484(G3dTex **p);
extern int func_ov000_021b7494(G3dTex **p);
extern int func_ov000_021b7474(G3dTex **p);

int func_ov000_021b71ac(G3dTex **arg0, u32 *texKey, u32 *tex4x4Key, u32 *plttKey) {
    u32 texSize;
    u32 tex4x4Size;
    u32 plttSize;
    G3dTex *tex = *arg0;
    int texOk = 1;
    int tex4x4Ok = 1;
    int plttOk = 1;

    texSize = NNS_G3dTexGetRequiredSize((const unsigned short *)tex);
    tex4x4Size = NNS_G3dTex4x4GetRequiredSize((const unsigned short *)tex);
    plttSize = NNS_G3dPlttGetRequiredSize((G3dTex *)tex);
    if (func_ov000_021b7484(arg0) != 0) {
        texSize = 0;
    }
    if (func_ov000_021b7494(arg0) != 0) {
        tex4x4Size = 0;
    }
    if (func_ov000_021b7474(arg0) != 0) {
        plttSize = 0;
    }
    if (texSize != 0) {
        *texKey = gNNS_GfdTexVramAllocFunc(texSize, 0, 0);
        if (*texKey == 0) {
            texOk = 0;
        }
    } else {
        *texKey = 0;
    }
    if (tex4x4Size != 0) {
        *tex4x4Key = gNNS_GfdTexVramAllocFunc(tex4x4Size, 1, 0);
        if (*tex4x4Key == 0) {
            tex4x4Ok = 0;
        }
    } else {
        *tex4x4Key = 0;
    }
    if (plttSize != 0) {
        *plttKey = gGfdPlttVramAlloc(plttSize, tex->tex4x4Flags & 0x8000, 0);
        if (*plttKey == 0) {
            plttOk = 0;
        }
    } else {
        *plttKey = 0;
    }
    if (!texOk || !tex4x4Ok || !plttOk) {
        if (*plttKey != 0) {
            gGfdFreePlttVram(*plttKey);
        }
        if (*tex4x4Key != 0) {
            gGfdFreeTexVramFunc(*tex4x4Key);
        }
        if (*texKey != 0) {
            gGfdFreeTexVramFunc(*texKey);
        }
        return 0;
    }
    return 1;
}
