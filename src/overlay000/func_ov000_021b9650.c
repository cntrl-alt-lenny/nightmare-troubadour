#include "game/memory_clear.h"

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

extern HeapInfo data_02096f64;
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *block, int group);

typedef struct Texture Texture;

typedef struct {
    Texture *unk0;
    void *unk4;
    void *unk8;
} Unk021b92ac;

extern Texture *func_ov000_021b9928(void *file);
extern void *func_ov000_021b96f4(void *source);

Unk021b92ac *func_ov000_021b9650(int kind, void *source) {
    Unk021b92ac *result;
    Unk021b92ac *other = source;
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
