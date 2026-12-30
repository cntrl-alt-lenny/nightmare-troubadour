#include <nnsys/fnd_heap.h>
#include "game/main_shared.h"
#include <nitro/mi.h>
#include "game/ov000_object.h"

extern void func_02007564(void *block, int group);

extern G3dTex *func_ov000_021b9928(void *file);
extern G3dTex *func_ov000_021b96f4(Ov000TextureInfo *source);

Ov000Texture *func_ov000_021b9650(int kind, void *source) {
    Ov000Texture *result;
    Ov000TextureInfo *other = source;
    result = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, sizeof(*result), 4);
    if (result)
        func_02007564(result, 0);
    MI_CpuClear32(result, sizeof(*result));
    switch (kind) {
    case 0:
        result->unk0 = func_ov000_021b9928(source);
        result->unk4 = source;
        break;
    case 1:
        result->unk0 = func_ov000_021b96f4(other);
        result->unk4 = other->unk0;
        result->unk8 = other->unk8;
        break;
    }
    return result;
}
