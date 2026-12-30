#include <nnsys/fnd_heap.h>
#include "../game/main_shared.h"
#include "../game/ov000_object.h"
#include "../game/library_objects.h"

extern int (*gGfdFreeTexVramFunc)(u32 key);
extern int (*gGfdFreePlttVram)(u32 key);
extern void func_02034e7c(G3dTex *tex, u32 *texKey, u32 *tex4x4Key);
extern u32 func_02034ddc(G3dTex *tex);
extern void func_02007214(void *p);

static inline void FreeBlock(void *block) {
    func_02007214(block);
    NNS_FndFreeToExpHeap(data_02095644.unk2c, block);
}

int func_ov000_021b6f20(void *context) {
    Ov000Texture *texture = context;
    u32 texKey;
    u32 tex4x4Key;
    u32 plttKey;
    void *tex = texture->unk0;

    func_02034e7c(tex, &texKey, &tex4x4Key);
    plttKey = func_02034ddc(tex);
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
