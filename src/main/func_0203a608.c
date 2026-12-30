typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 signature;
    u32 unk4;
    u32 unk8;
    u16 headerSize;
    u16 blockCount;
} G3dResFile;

typedef struct G3dModelSet G3dModelSet;
typedef struct G3dTex G3dTex;

typedef int (*PlttVramFreeFunc)(u32 key);
typedef int (*FreeFunc)(u32 key);

extern PlttVramFreeFunc gGfdFreePlttVram;
extern FreeFunc gGfdFreeTexVramFunc;

extern void *NNS_G3dGetMdlSet(G3dResFile *file);
extern void *NNS_G3dGetTex(G3dResFile *file);
extern void func_02036924(G3dModelSet *set);
extern u32 func_02036f68(G3dTex *tex);
extern void func_02037008(G3dTex *tex, u32 *texKey, u32 *tex4x4Key);

void func_0203a608(G3dResFile *file) {
    switch (file->signature) {
    case 0x30444d42: { /* 'BMD0' */
        G3dModelSet *set = NNS_G3dGetMdlSet(file);

        if (NNS_G3dGetTex(file) != 0) {
            func_02036924(set);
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
        plttKey = func_02036f68(tex);
        func_02037008(tex, &texKey, &tex4x4Key);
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
