#include "game/library_objects.h"
typedef unsigned short u16;
typedef unsigned int u32;

u32 func_02036f68(G3dTex *tex) {
    u32 key;

    tex->plttFlags &= ~1;
    key = tex->plttKey;
    tex->plttKey = 0;
    return key;
}
