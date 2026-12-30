#include "game/types.h"
#include "../game/model_resources.h"

typedef int (*PlttVramFreeFunc)(u32 key);
typedef int (*FreeFunc)(u32 key);

extern PlttVramFreeFunc gGfdFreePlttVram;
extern FreeFunc gGfdFreeTexVramFunc;

extern void *NNS_G3dGetMdlSet(G3dResFile *file);
extern void *NNS_G3dGetTex(G3dResFile *file);
extern void func_020347d8(ModelSet *set);
extern u32 func_02034e1c(G3dTex *tex);
extern void func_02034ebc(G3dTex *tex, u32 *texKey, u32 *tex4x4Key);

void func_020384bc(G3dResFile *file) {
    switch (file->signature) {
    case 0x30444d42: { /* 'BMD0' */
        ModelSet *set = NNS_G3dGetMdlSet(file);

        if (NNS_G3dGetTex(file) != 0) {
            func_020347d8(set);
        }
    }
    /* fall through */
    case 0x30585442: { /* 'BTX0' */
        G3dTex *tex = NNS_G3dGetTex(file);
        u32 plttKey;
        u32 texKey;
        u32 tex4x4Key;

        if (tex == 0) {
            return;
        }
        plttKey = func_02034e1c(tex);
        func_02034ebc(tex, &texKey, &tex4x4Key);
        if (plttKey != 0) {
            gGfdFreePlttVram(plttKey);
        }
        if (tex4x4Key != 0) {
            gGfdFreeTexVramFunc(tex4x4Key);
        }
        if (texKey != 0) {
            gGfdFreeTexVramFunc(texKey);
        }
        return;
    }
    case 0x30414342: /* 'BCA0' */
    case 0x30415642: /* 'BVA0' */
    case 0x30414d42: /* 'BMA0' */
    case 0x30505442: /* 'BTP0' */
    case 0x30415442: /* 'BTA0' */
        return;
    default:
        return;
    }
}
