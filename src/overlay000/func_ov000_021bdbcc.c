#include "game/memory_clear.h"
#include "game/ov000_object.h"

typedef struct Unk021b92ac Unk021b92ac;
extern void *func_020270d8(int id);
extern Unk021b92ac *func_ov000_021b9650(int kind, void *source);

void func_ov000_021bdbcc(void) {
    void *file = func_020270d8(0);

    MI_CpuClear32(&data_ov000_0225a850, sizeof(data_ov000_0225a850));
    data_ov000_0225a850.unk0 = func_ov000_021b9650(0, file);
}
