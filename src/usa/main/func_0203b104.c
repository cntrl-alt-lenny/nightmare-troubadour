#include "../game/library_objects.h"
#include "game/types.h"

extern void *NNS_G3dGetResDataByName(const G3dDictionary *dict, const G3dResName *name);

void func_0203b104(G3dTex *texture, const G3dResName *name, G3dMatResult *result) {
    G3dPlttDictData *palette = NNS_G3dGetResDataByName(
        (G3dDictionary *)((char *)texture + texture->plttDictOffset), name);
    u16 base = texture->plttKey;
    u16 offset = palette->offset;

    if (!(palette->flags & 1)) {
        offset >>= 1;
        base >>= 1;
    }
    result->plttBase = offset + base;
}
