#include "../game/library_objects.h"
#include "game/types.h"

extern void *NNS_G3dGetResDataByName(const G3dDictionary *dict, const G3dResName *name);
extern int Fx_Divide(int numerator, int denominator);

void func_0203b11c(G3dTex *texture, const G3dResName *name, G3dMatResult *result) {
    G3dTexDictData *data = NNS_G3dGetResDataByName(&texture->texDict, name);
    u32 base;
    u32 w;
    u32 h;

    if ((data->texImageParam & 0x1c000000) != 0x14000000) {
        base = texture->texKey & 0xffff;
    } else {
        base = texture->tex4x4Key & 0xffff;
    }
    result->texImageParam &= 0xc00f0000;
    result->texImageParam |= data->texImageParam + base;
    result->width = data->size & 0x7ff;
    result->height = (data->size & 0x3ff800) >> 11;
    w = data->size & 0x7ff;
    h = (data->size >> 11) & 0x7ff;
    result->magW = (w == result->width) ? 0x1000 : Fx_Divide(w << 12, result->width << 12);
    result->magH = (h == result->height) ? 0x1000 : Fx_Divide(h << 12, result->height << 12);
}
