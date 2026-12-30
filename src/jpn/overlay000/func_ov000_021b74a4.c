#include <nnsys/fnd_heap.h>
#include "../game/main_shared.h"
#include <nitro/mi.h>
#include "../game/ov000_object.h"

extern void func_02007458(void *block, int group);

extern G3dTex *func_ov000_021b777c(void *file);
extern G3dTex *func_ov000_021b7548(Ov000TextureInfo *source);

Ov000Texture *func_ov000_021b74a4(int kind, void *source) {
    Ov000Texture *result;
    Ov000TextureInfo *other = source;
    result = NNS_FndAllocFromExpHeapEx(data_02095644.unk2c, sizeof(*result), 4);
    if (result)
        func_02007458(result, 0);
    MI_CpuClear32(result, sizeof(*result));
    switch (kind) {
    case 0:
        result->unk0 = func_ov000_021b777c(source);
        result->unk4 = source;
        break;
    case 1:
        result->unk0 = func_ov000_021b7548(other);
        result->unk4 = other->unk0;
        result->unk8 = other->unk8;
        break;
    }
    return result;
}
