#include "../game/library_objects.h"
typedef unsigned short u16;
typedef unsigned int u32;

void func_02034ebc(G3dTex *tex, u32 *texKey, u32 *tex4x4Key) {
    tex->texFlags &= ~1;
    tex->tex4x4Flags &= ~1;
    *texKey = tex->texKey;
    tex->texKey = 0;
    *tex4x4Key = tex->tex4x4Key;
    tex->tex4x4Key = 0;
}
