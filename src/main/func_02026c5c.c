#include "game/memory_clear.h"

typedef struct {
    void *unk0;
    void *unk4;
    void *unk8;
} UnkStruct_021ab294;

extern UnkStruct_021ab294 *data_021ab294;

void func_02026c5c(UnkStruct_021ab294 *work) {
    data_021ab294 = work;
    MI_CpuClear32(work, sizeof(*work));
}
